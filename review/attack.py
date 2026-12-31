"""Counterexample search against the reference comparison law. No proof imports."""
import ctypes as ct, os, sys, random, itertools, json, math, shutil
from pathlib import Path
root=Path(__file__).resolve().parents[1]
out=Path(os.environ['BUILD']).resolve()
cases=('inv','nand2','nor2','tg','read6')
F,I=ct.c_double,ct.c_int
def array(k,a):return (k*len(a))(*a)
def space():
    if shutil.disk_usage(out).free<4_000_000_000:raise RuntimeError('disk floor')

class Circuit:
    def __init__(self,name):
        self.name=name
        self.path=root/'cases'/(name+'.net')
        self.source=self.path.read_text()
        lines=[w.split('#')[0].split() for w in self.source.splitlines()]
        def rows(t):return [r[1:] for r in lines if r and r[0]==t]
        self.nodes={u:(mode=='high',*map(int,ns)) for u,mode,*ns in rows('node')}
        self.n=len(self.nodes)
        self.ramps={u:(mode=='down',int(t)) for u,mode,t in rows('ramp')}
        self.tests=[(r[1],1 if r[0]=='below' else -1,*map(int,r[2:])) for r in lines if r and r[0] in ('above','below')]
        self.end=max(r[-1] for r in self.tests)
        self.target='BL' if name=='read6' else 'Y'
        self.which=next(k for k,r in enumerate(self.tests) if r[0]==self.target)
        self.mos=[(t,d,g,s) for t,d,g,s,num in rows('mos') for _ in range(int(num))]
        self.fingers=len(self.mos)
        self.index={u:j for j,u in enumerate(self.nodes)}
        self.index.update({'V':-2,'0':-1})
        for u,(down,t) in self.ramps.items():self.index[u]=-10-2*t-down
        self.wire=array(I,[i for t,*pins in self.mos for i in (int(t=='p'),*(self.index[k] for k in pins))])
        self.guards={}
        for line in self.path.with_suffix('.plan').read_text().splitlines():
            w=line.split()
            if w[0]=='guard':self.guards[w[1]]=(w[2]=='-',int(w[3]),int(w[-1]))
        self.rails=tuple(map(int,rows('rail')[0]))
        self.temps=tuple(map(int,rows('temp')[0]))
        self.offset=int(rows('offset')[0][0])

    def settings(self):
        rng=random.Random(31769)
        # Physical gate polarities slowing the tested transition, and their reverse.
        slow=1 if self.name=='nor2' else -1
        for rail,temp in itertools.product(self.rails,self.temps):
            for k in range(24):
                initial=[];caps=[]
                for j,(high,a,b,c,d) in enumerate(self.nodes.values()):
                    if k<8:
                        dist=(a,b)[(k//2)%2]
                        cap=(c,d)[k%2]
                    else:
                        dist=rng.choice((a,b));cap=rng.choice((c,d))
                    initial.append(rail-dist if high else dist)
                    caps.append(cap)
                def pattern(i,t,d,g,s):
                    if k<4:return slow
                    if k<8:return -slow
                    if k==8:return 1 if t=='p' else -1
                    if k==9:return -1 if t=='p' else 1
                    if k==10:return (-1)**i
                    if k==11:return -(-1)**i
                    return rng.choice((-1,1))
                shifts=[self.offset*pattern(i,*m) for i,m in enumerate(self.mos)]
                yield [rail,temp,initial,caps,shifts]
        u=rng.uniform
        for k in range(64):
            rail=u(*self.rails)
            temp=u(*self.temps)
            initial=[];caps=[]
            for high,a,b,c,d in self.nodes.values():
                dist=u(a,b)
                initial.append(rail-dist if high else dist)
                caps.append(u(c,d))
            yield [rail,temp,initial,caps,[u(-self.offset,self.offset) for _ in self.mos]]

    def trace(self,settings,mesh,end=None):
        rail,temp,initial,caps,shifts=settings
        data=array(F,[v/1000 for v in initial]+caps+[v/1000 for v in shifts])
        steps=mesh*(end or self.end)
        buf=(F*((steps+1)*self.n))()
        rc=integrate(self.n,self.fingers,self.wire,data,F(rail/1000),F(temp),steps,F(1/mesh),buf)
        if rc:raise RuntimeError((rc,self.name,settings))
        return {u:[v*1000 for v in buf[j::self.n]] for j,u in enumerate(self.nodes)}

    def margins(self,x,mesh):
        return [s*(k-(max if s==1 else min)(x[u][mesh*a:mesh*b+1])) for u,s,k,a,b in self.tests]

    def attack(self):
        margins=[math.inf]*len(self.tests)
        worst=None;late=-1;delta=0;guard=math.inf;above=below=0
        deck=list(self.settings())
        node,s,k,start,end=self.tests[self.which]
        for i,z in enumerate(deck):
            if i%20==0:space()
            fine=self.trace(z,4)
            m=self.margins(fine,4)
            coarse=self.margins(self.trace(z,2),2)
            if min(m+coarse)<=0:raise ValueError(('window',i,m,coarse))
            delta=max(delta,max(abs(x-y) for x,y in zip(m,coarse)))
            margins=list(map(min,margins,m))
            for u,(neg,a,b) in self.guards.items():
                l,h=min(fine[u]),max(fine[u])
                above=max(above,h-z[0]);below=max(below,-l)
                if neg:l,h=z[0]-h,z[0]-l
                guard=min(guard,l-a,b-h)
            if guard<=0:raise ValueError(('guard',i,guard))
            j=max(t for t,x in enumerate(fine[node]) if s*(k-x)<=0)
            t=(j+(k-fine[node][j])/(fine[node][j+1]-fine[node][j]))/4
            if t>late:late=t;worst=i
        print(self.name,'min margins',margins,'max change',delta,'above,below rail',above,below,
              'guard',guard,'last interpolated crossing',late,'trial',worst,flush=True)
        z=deck[worst]
        idx=self.index[node]
        def margin(t,cap,mesh):
            q=[*z];q[3]=list(z[3]);q[3][idx]=cap
            return s*(k-self.trace(q,mesh,t)[node][-1])
        def show(t,cap):
            return [margin(t,cap,i) for i in (8,16)]
        orig=z[3][idx]
        early=math.floor(late)
        while margin(early,orig,16)>0:early-=1
        while margin(early+1,orig,16)<=0:early+=1
        low=self.nodes[node][-1];high=low*2
        while margin(start,high,8)>0:
            high*=2
            if high>5000:raise ValueError('no load witness')
        while high>low+1:
            mid=(low+high)//2
            if margin(start,mid,8)>0:low=mid
            else:high=mid
        while margin(start,high,16)>0:high+=1
        while margin(start,high-1,16)<=0:high-=1
        changes={}
        for kind,t,c,neighbor in [('early',early,orig,show(early+1,orig)),('heavy',start,high,show(start,high-1))]:
            bad=show(t,c)
            if max(bad)>=0 or min(neighbor)<=0:raise ValueError(('resolve',kind,bad,neighbor))
            edits=[]
            for r in self.source.splitlines():
                w=r.split()
                if w[1]==node and kind=='early' and w[0] in ('below','above'):w[-2]=str(t)
                if w[1]==node and kind=='heavy' and w[0]=='node':w[-1]=str(c)
                edits.append(' '.join(w))
            variant='\n'.join(edits)+'\n'
            tag=self.name+'_'+kind
            (out/(tag+'.net')).write_text(variant)
            (out/(tag+'.plan')).write_bytes(self.path.with_suffix('.plan').read_bytes())
            changes[kind]=dict(time=t,load=c,margin=bad,neighbor=neighbor)
            print(tag,changes[kind],flush=True)
        return dict(worst=worst,settings=z,crossing=late,margins=margins,step_change=delta,
                    excursions=[above,below],guard=guard,changes=changes)
if __name__=='__main__':
    integrate=ct.CDLL(str(out/'transient.so')).trajectory
    for name in sys.argv[1:] or cases:
        result=Circuit(name).attack()
        (out/(name+'.attack')).write_text(json.dumps(result,indent=2)+'\n')
