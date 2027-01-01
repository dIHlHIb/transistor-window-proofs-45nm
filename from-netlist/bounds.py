"""Integer comparison units: mV, fs, micro-fC and micro-mA."""
from functools import lru_cache
from pathlib import Path
import ctypes as C,os
from net import need

class Lost(Exception): pass

def ceil(a,b):
    return -((-a)//b)

def oracle(qa,ia,rel):
    if not os.environ.get('BUILD'):raise Lost('set BUILD to the compiled library directory')
    upper=C.CDLL(str(Path(os.environ['BUILD'])/'oracle.so')).upper
    I=C.c_int
    upper.argtypes=[C.POINTER(I)]+[I]*7+[C.POINTER(I)]
    upper.restype=I
    @lru_cache(maxsize=100000)
    def call(temp,p,pin,s,q,box):
        t=I()
        key=(*temp,*box)
        if any(abs(x)>5000 for x in key) or any(l>h for l,h in zip(key[::2],key[1::2])):
            raise Lost('voltage domain '+str(key))
        visits=upper((I*8)(*key),p,pin,s,int(q),qa,ia,rel,C.byref(t))
        if visits<=0:raise Lost('device subdivision '+str((key,p,pin,s,q)))
        call.visits+=visits
        return t.value
    call.visits=0
    return call

class Circuit:
    def __init__(self,z,rail,temp,call):
        self.rail=rail
        self.temp=temp
        self.shift=z['shift']
        self.call=call
        self.inputs=z['inputs']
        self.nodes=list(z['nodes'])
        self.sides=range(2*len(self.nodes))
        self.ref=[v[0] for v in z['nodes'].values()]
        self.c=[v[3]*1000 for v in z['nodes'].values() for _ in (1,-1)]
        self.start=[x for r,l,h,c in z['nodes'].values() for x in ((-l,h) if r else (h,-l))]
        self.targets=[]
        for k,row in z['outputs'].items():
            i=self.nodes.index(k)
            for u in row[1:]:
                self.targets.append((k,u,2*i+self.ref[i]))
        self.ports=[[] for _ in self.nodes]
        for p,*pins in z['mos']:
            for j,k in enumerate(pins):
                if k in self.nodes:
                    self.ports[self.nodes.index(k)].append((int(p=='p'),j,tuple(pins)))

        self.sets=[frozenset([k]) for k in self.nodes]
        edges=[{d,s} for _,d,g,s in z['mos'] if d in self.nodes and s in self.nodes]
        for subset in self.sets:
            if len(subset)>=4 or len(self.sets)>40:continue
            for e in edges:
                nxt=subset|e
                if e&subset and nxt not in self.sets:self.sets.append(nxt)
        self.faces=range(len(self.sets)*2)
        self.relative=[]
        for subset in self.sets:
            terms=[]
            for p,*pins in z['mos']:
                d,g,s=pins
                indices=([3] if d in subset and s in subset else
                         [j for j in (0,2) if pins[j] in subset])
                if g in subset:indices.append(1)
                for j in indices:terms.append((int(p=='p'),j,tuple(pins)))
            if len(subset)>1:self.ports.append(terms)
            for sign in range(2):
                diffs=[]
                for i,k in enumerate(self.nodes):
                    other=subset^{k}
                    if other and other not in self.sets: continue
                    r=2*self.sets.index(other)+sign if other else None
                    diffs.append((2*i+(sign^(k in subset)),r))
                self.relative.append(diffs)

    def volt(self,g,t,u):
        # Coordinates relative to the initial rail. Both D and S may move.
        low,high=self.rail
        d={'V':(low,high,0,0),'0':(0,0,low,high)}
        for k,(a,b,tau) in self.inputs.items():
            if not tau:d[k]=d['V' if a else '0'];continue
            r=tau*1000
            first=min(t,r);last=min(u,r)
            x=(low*first//r,ceil(high*last,r))
            y=(low*(r-last)//r,ceil(high*(r-first),r))
            d[k]=(*y,*x) if a else (*x,*y)
        for i,k in enumerate(self.nodes):
            h,w=g[2*i:2*i+2]
            d[k]=(low-w,high+h,-h,w) if self.ref[i] else (-w,h,low-h,high+w)
        return d

    def total(self,d,i,q):
        result=0
        s=1-2*(i%2)
        for p,j,(D,G,S) in self.ports[i//2]:
            a,b=2*p,2*p+1
            x,y=self.shift if not p else (-self.shift[1],-self.shift[0])
            box=(d[D][a],d[D][b],d[G][a]+x,d[G][b]+y,d[S][a],d[S][b])
            result+=self.call(self.temp,p,j,s*(1-2*p),q,box)
        return result

    def charge(self,g,t,u):
        d=self.volt(g,t,u)
        return [self.total(d,i,True) for i in self.sides]

    def launch(self):
        k=[a*b+d for a,b,d in zip(self.start,self.c,self.charge(self.start,0,0))]
        return [sum(k[2*self.nodes.index(j)+s] for j in A) for A in self.sets for s in (0,1)]

    def thresholds(self):
        return [(i,(v,v) if i%2==0 else (self.rail[0]-v,self.rail[1]-v)) for k,v,i in self.targets]


class Slab:
    def __init__(self,c,t,u,g):
        self.c,self.t,self.u,self.g=c,t,u,g
        self.cache={}

    def debit(self,i,l):
        # Upper bound on -signed device charge for x_i >= l in g.
        key=i,l
        if key not in self.cache:
            w=list(self.g)
            w[i^1]=min(-l,w[i^1])
            self.cache[key]=self.c.total(self.c.volt(w,self.t,self.u),i^1,True)
        return self.cache[key]

    def upper(self,i,k):
        # q_i <= k. Either x_i <= l, or we can use the conditional debit.
        g=self.g
        C=self.c.c[i]
        w=g[i]
        if C*w-self.debit(i,w)<=k:return w
        for _ in range(2):
            h=ceil(k+self.debit(i,w),C)
            if h>=w: break
            w=max(-g[i^1],h)
        return min(g[i],max(w,ceil(k+self.debit(i,w),C)))

    def wall(self,i,k):
        return self.c.c[i]*self.g[i]-self.debit(i,self.g[i])>k

    def rate(self,i,k,n):
        c=self.c
        v=list(self.g)
        for j,r in c.relative[i]:
            # On the last micro-fC of this signed sum.
            x=(k[r]+1 if r is not None else 0)-k[i]
            y=(n[r] if r is not None else 0)-n[i]+1
            v[j]=self.upper(j,max(x,y))
            if -v[j^1]>v[j]:return None
        return c.total(c.volt(v,self.t,self.u),i,False)
