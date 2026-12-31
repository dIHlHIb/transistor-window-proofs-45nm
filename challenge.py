"""Look for contradictions with a second law. Independent sampled evidence only."""
import os,sys,ctypes as ct,json,math,random,itertools
from pathlib import Path
from check import Deck

lib=ct.CDLL(str(Path(os.environ['BUILD']).resolve()/'testlaw.so'))
card=os.fsencode(os.environ['CARD'])
lib.prepare.argtypes=[ct.c_char_p]
lib.prepare.restype=None
lib.prepare(card)
lib.problem.restype=ct.c_char_p
lib.samples.restype=ct.c_long
lib.probe.restype=ct.c_double
I,F=ct.c_int,ct.c_double
def vector(ty,items): return (ty*len(items))(*items)

def boxes(name):
    path=Path('evidence')/(name+'.jsonl')
    n=0
    before=lib.samples()
    gap=[math.inf]*2
    for data in map(json.loads,path.read_text().splitlines()):
        for row in data['bounds']:
            pins=data['band']+row[:10]
            z=lib.probe(vector(I,pins))
            k=row[3]
            if not math.isfinite(z): raise ValueError(lib.problem())
            if z>row[-1]/1e6:
                raise ValueError(('bias outside bound',name,pins,z,row[-1]/1e6))
            gap[k]=min(gap[k],row[-1]/1e6-z)
            n+=1
    print(name,'bounds',n,'bias checks',lib.samples()-before,
          'min sampled slack (mA,fC)',*('%.4g'%u for u in gap),flush=True)

def simulations(name):
    deck=Deck(Path('cases/'+name+'.net').read_text())
    rng=random.Random(420)
    ns=list(deck.nodes)
    code={t:i for i,t in enumerate(ns)}
    code.update({'0':-1,'V':-2})
    for u,(rising,t) in deck.ramps.items(): code[u]=-10-2*t-int(not rising)
    fingers=[(k,*[code[z] for z in w]) for k,w,n in deck.devices for _ in range(n)]
    wire=vector(I,[z for row in fingers for z in row])
    def simulate(rail,temp,vec,mesh):
        steps=deck.end*mesh
        y=(F*((steps+1)*len(ns)))()
        if lib.simulate(len(ns),len(fingers),steps,F(1/mesh),F(rail),F(temp),
                        wire,vector(F,vec),y):
            raise ValueError(lib.problem())
        ans=[]
        for node,sgn,k,a,b in deck.tests:
            j=code[node]
            v=max(sgn*y[m*len(ns)+j] for m in range(a*mesh,b*mesh+1))
            ans.append(sgn*k-1000*v)
        if min(ans)<=0: raise ValueError(('apparent counterexample',name,rail,temp,vec,ans))
        return ans
    worst=[math.inf]*len(deck.tests)
    delta=0
    for rail,temp,c,pattern in itertools.product(deck.rail,deck.temp,(0,1),range(4)):
        rail/=1000
        start=[(0 if x.launch>0 else rail)+x.launch*rng.choice(x.start)/1000 for x in deck.nodes.values()]
        caps=[x.load[c] for x in deck.nodes.values()]
        offsets=[]
        for k,d,g,s in fingers:
            direction=1 if k else -1
            if pattern==1: direction=-direction
            if pattern==2: direction=-1 if g<=-10 else 1
            if pattern==3: direction=rng.choice([-1,1])
            offsets.append(direction*deck.offset/1000)
        vec=start+caps+offsets
        a=simulate(rail,temp,vec,2)
        b=simulate(rail,temp,vec,4)
        delta=max(delta,max(abs(u-v) for u,v in zip(a,b)))
        worst=[min(x,y) for x,y in zip(worst,b)]
    print(name,'32 corners, dt 0.5 and 0.25 ps, worst sampled spare (mV)',
          *(round(x,4) for x in worst),'max change (mV)',round(delta,5),flush=True)

if __name__=='__main__':
    for n in sys.argv[2:]:
        if sys.argv[1] in ('bias','both'): boxes(n)
        if sys.argv[1] in ('sim','both'): simulations(n)
