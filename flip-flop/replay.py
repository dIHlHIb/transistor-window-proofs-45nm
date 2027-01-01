"""Independent replay in Python. Input is the circuit, a proof and terminal ceilings.
No numerical model or proposal code is executed here except in --fresh mode."""
from pathlib import Path
import hashlib,json,gzip,sys,os,ctypes
def need(x,*args):
    if not x:raise ValueError(args)
def ceil(a,b):return -(-a//b)
raw=Path('cell.json').read_bytes()
need(hashlib.sha256(raw).hexdigest()=='7f1078d278c5ad27c3ec1babf0e206138432e080aeb33481042ce2e22c770a56')
deck=json.loads(raw)
nodes='XMKYQB'
F=range(12)
pairs=[(0,2),(6,8),(1,3),(7,9),(3,5),(9,11)]
cp=[2500,2500,1300,2000,1500,1000]
def inv(i):return (i+6)%12
def check_box(g):
    need(len(g)==12 and all(g[j]+g[j+6]>=0 for j in range(6)),g)
def pinset():
    for p,d,g,s,n in deck['groups_DGS']:
        for _ in range(n):yield int(p=='p'),[d,g,s]
class Replay:
    def __init__(self,header,verify=None):
        self.case=header
        self.bit,self.v,self.w,self.cold,self.hot=header
        need(self.bit in (0,1) and 970<=self.v<=self.w<=1030 and 0<=self.cold<=self.hot<=85)
        self.flip=[(j in (1,3,5)) ^ self.bit for j in range(6)]
        self.caps=[deck['shunt_aF'][j] for j in nodes]
        self.terms=[[ (p,pins,pins.index(j)) for p,pins in pinset() if j in pins] for j in nodes]
        self.db={};self.used=set();self.trace=[];self.checks=[];self.leaves=0;self.verify=verify
    def stepdata(self,fp):
        h=fp.readline()
        need(h,'truncated')
        self.words=iter(map(int,h.split()))
        for line in fp:
            if line=='.\n':return
            *k,u,n,m,top=map(int,line.split())
            need(len(k)==12 and k[:2]==[self.cold,self.hot] and k[2] in (0,1) and
                 k[3] in range(4) and k[4] in (-1,1) and k[5] in (0,1) and
                 not (k[3]==3 and k[5]) and all(-2500<=k[a]<=k[a+1]<=2500 for a in (6,8,10)))
            need(n>=m>=1 and -10**9<top<=u<10**9 and tuple(k) not in self.db,k)
            if self.verify:self.verify(k,u)
            self.db[tuple(k)]=u
            self.leaves+=m
        raise ValueError('missing terminator')
    def get(self,n):return [next(self.words) for _ in range(n)]
    def inputs(self,t,end):
        need(-100000<=t<=end<=100000 and not any(t<a<end for a in (-62000,-6000,6000,94000)))
        def clk(k):return max(0,min(12000,k+6000,106000-k))
        a,b=sorted([clk(t),clk(end)])
        self.drive={'C':(a,b),'N':(12000-b,12000-a),'V':(12000,12000),'0':(0,0)}
        self.drive['D']=(self.bit*12000,)*2 if t>=-62000 and end<=6000 else (0,12000)
    def current_or_charge(self,g,i,q,partner=None,omit=False):
        check_box(g)
        def bias(n,p):
            if n in nodes:
                j=nodes.index(n)
                if p==self.flip[j]:return -g[j+6],g[j]
                return self.v-g[j],self.w+g[j+6]
            l,h=self.drive[n]
            if p:l,h=12000-h,12000-l
            return self.v*l//12000,ceil(self.w*h,12000)
        total=0
        for p,pins,j in self.terms[i%6]:
            if partner!=None and nodes[partner%6] in pins:
                need(set((pins[0],pins[2]))=={nodes[partner%6],nodes[i%6]} and i//6==partner//6 and
                     self.flip[i%6]==self.flip[partner%6] and not q)
                if omit:continue
                j=3
            sign=1-2*(p^self.flip[i%6]^(i//6))
            d,r,s=(bias(n,p) for n in pins)
            k=self.cold,self.hot,p,j,sign,q,*d,r[0]-25,r[1]+25,*s
            total+=self.db[k]
            self.used.add(k)
        return total
    def charge(self,g,i,y):
        # Upper bound over an entire signed lower strip.
        box=g.copy()
        need(-g[inv(i)]<=y<=g[i],g,i,y)
        box[i]=y
        j=i%6
        d=self.current_or_charge(box,i,1)+(1-2*(i//6))*self.offset[j]
        a=cp[j]
        return max(ceil((self.caps[j][0]+a)*(c*y+d),c+a) for c in self.caps[j])
    def rate(self,g,i):
        def I(j):return self.current_or_charge(g,j,0)
        def ratios(j):
            l,h=self.caps[j%6];a=cp[j%6]
            return [(l+a,l+a),(l+a,h+a)]
        if i<12:
            u=I(i)
            return max(ceil(a*u,b) for a,b in ratios(i))
        j,k=pairs[i-12]
        both=self.current_or_charge(g,j,0,k)+self.current_or_charge(g,k,0,j,True)
        u,v=I(j),I(k)
        # For the common-scale part retain the cancelled pair, then
        # pay only the residual at the heavier end.
        return max(ceil(min(a*d,c*b)*both+max(a*d-c*b,0)*u+max(c*b-a*d,0)*v,b*d)
                   for a,b in ratios(j) for c,d in ratios(k))
    def local(self,g,q,i):
        while True:
            j=next(self.words)
            if j==-1:return self.rate(g,i)
            if j==-2:
                need(any(q[h]+q[inv(h)]<0 for h in range(6)))
                return None
            if j==-3:
                h=next(self.words)
                need(h in F and self.charge(g,h,g[h]) < -q[inv(h)])
                return None
            need(j in F)
            h=next(self.words)
            need(-g[inv(j)]<=h<g[j])
            need(self.charge(g,inv(j),-h)<-q[j],j,h,q)
            g[j]=h
    def region(self,g,peak,i,z):
        q=peak.copy()
        if i<12:q[inv(i)]=min(q[inv(i)],-z)
        else:
            a,b=pairs[i-12]
            q[inv(a)]=min(q[inv(a)],q[b]-z)
            q[inv(b)]=min(q[inv(b)],q[a]-z)
        for bound,(a,b) in zip(q[12:],pairs):
            q[a]=min(q[a],bound+q[inv(b)])
            q[b]=min(q[b],bound+q[inv(a)])
        j=next(self.words)
        if j==-1:return self.local(g.copy(),q,i)
        need(0<=j<6)
        n=next(self.words)
        need(2<=n<=128)
        a=-g[j+6];span=g[j]-a
        upper=[]
        for l in range(n):
            x=g.copy()
            x[j+6]=-(a+span*l//n)
            x[j]=a+span*(l+1)//n
            r=self.local(x,q,i)
            if r!=None:upper.append(r)
        return max(upper,default=None)
    def run(self,fp,stop=100000):
        self.stepdata(fp)
        self.inputs(-100000,-100000)
        need(self.get(2)==[-100000,0])
        self.offset=self.get(6);k=self.get(12)
        prev=[self.w]*6+[0]*6
        for i in F:need(self.charge(prev,i,prev[i])<k[i])
        k.extend(k[a]+k[b] for a,b in pairs)
        need(next(self.words,None)==None)
        t=-100000
        while t<stop:
            self.stepdata(fp)
            start,dt=self.get(2)
            need(start==t and dt>0)
            self.inputs(t,t+dt)
            g=self.get(12)
            check_box(g)
            n=self.get(18)
            peak=list(map(max,k,n))
            skip=set()
            for i,(a,b) in enumerate(pairs,12):
                if n[i]>=n[a]+n[b]:
                    peak[i]=peak[a]+peak[b]
                    skip.add(i)
            outer=list(map(max,g,prev))
            for i in F:
                face=-self.charge(outer,inv(i),-g[i])
                need(peak[i]<face,t,i,peak[i],face)
                self.checks.append(('wall',k[i],n[i],face))
            for i in range(18):
                if i in skip:continue
                z=(n[i] if dt==38000 else min(k[i],n[i]))-1
                r=self.region(g,peak,i,z)
                if r!=None:
                    need(k[i]*1000+dt*r<=1000*n[i],t,i,k[i],r,dt,n[i])
                    need(z<n[i] and z*1000+max(dt*r,0)<1000*n[i],t,i,z,n[i])
                    self.checks.append(('step',k[i],n[i],z,r,dt))
            need(next(self.words,None)==None)
            margin=(self.v-800 if self.bit else 200)-g[4]
            self.trace.append((t,t+dt,margin,g))
            k=n;prev=g;t+=dt
        need(t==stop and not fp.read() and len(self.used)==len(self.db))
        return self
def run(path,verify=None,stop=100000):
    with (gzip.open if str(path).endswith('.gz') else open)(path,'rt') as fp:
        return Replay(list(map(int,fp.readline().split())),verify).run(fp,stop)
if __name__=='__main__':
    p=run(sys.argv[1],stop=int(sys.argv[2]) if len(sys.argv)>2 else 100000)
    print(p.case,len(p.db),p.leaves,len(p.checks),p.trace[-1])
