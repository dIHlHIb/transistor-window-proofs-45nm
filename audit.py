"""Second arithmetic and wiring check on saved bounds. No imports from the solver."""
from fractions import Fraction as Rat
from pathlib import Path
from hashlib import sha256
import json, sys

def check(ok):
    if not ok: raise ValueError("ledger rejected")

def parse(p):
    return [x.split() for x in p.read_text().splitlines() if x.strip()]

def validate(net,plan,receipt):
    lines=parse(net)
    def entries(key): return [w[1:] for w in lines if w[0]==key]
    def param(key):
        row,=entries(key)
        return list(map(int,row))
    rail=param("rail")
    t0,t1=param("temp")
    offset,=param("offset")
    inputs={'V':1,'0':0}
    controls={k:(1 if s=='up' else 0,int(t)) for k,s,t in entries('ramp')}
    launch={k:(s=='high',int(a),int(b)) for k,s,a,b,_,_ in entries('node')}
    loads={k:(int(c),int(d)) for k,_,_,_,c,d in entries('node')}
    pins={k:[] for k in loads}
    for kind,d,g,s,m in entries('mos'):
        for j,node in enumerate([d,g,s]):
            if node in pins:
                pins[node].append((kind=='p',j,(d,g,s),int(m)))
    tests=[(n,int(v),int(a),int(b),key=='above') for key in ('above','below')
           for n,v,a,b in entries(key)]
    horizon=max(z[3] for z in tests)
    # An affine voltage is stored as (rail coefficient, lower, upper), all integer mV.
    def project(v,flip):
        a,l,h=v
        if flip: a,l,h=1-a,-h,-l
        return min(a*u+l for u in rail),max(a*u+h for u in rail)
    def voltage(w,s):
        return (1,-w[1],-w[0]) if s else (0,*w)
    guards={w[1]:(w[2]=='-',*map(int,w[3:])) for w in parse(plan) if w[0]=='guard'}
    stages=[(k,int(x),int(y)) for key,k,x,y in (w for w in parse(plan) if w[0]=='drop')]
    check(set(launch)==set(guards))
    for n,(rev,a,b,c,d) in guards.items():
        s,l,h=launch[n]
        z,u=project(voltage([l,h],s),rev)
        check(a<b<=z<=u<=c<d)
    ids=[sha256(f.read_bytes()).hexdigest() for f in (net,plan)]
    allbands=[]
    for line in receipt.read_text().splitlines():
        r=json.loads(line)
        tl,th=r['band']
        check(r['id']==ids and t0==tl<th<=t1)
        t0=th
        tape={}
        for row in r['bounds']:
            check(len(row)==12 and all(type(v)==int for v in row))
            tape.setdefault(tuple(row[:10]),[]).append(row[-1])
        region={n:(g[1],g[-1]) for n,g in guards.items()}
        def bound(n,a,b,sign,charge,steady):
            vals={m:voltage((a,b) if n==m else region[m],guards[m][0]) for m in guards}
            for k,high in inputs.items(): vals[k]=(high,0,0)
            for k,(high,t) in controls.items(): vals[k]=(high,0,0)
            total=0
            for p,j,ends,m in pins[n]:
                orient=-sign if guards[n][0]!=p else sign
                key=[int(p),j,orient,int(charge)]
                for i,e in enumerate(ends):
                    l,h=project(vals[e],p)
                    if e in controls and not steady: l,h=0,rail[1]
                    shift=offset if i==1 else 0
                    key.extend([l-shift,h+shift])
                total+=m*min(tape[tuple(key)])
            return Rat(total,10**6)
        numbers=[]
        def layer(n,u,v,rising,steady):
            s=1 if rising else -1
            gain=Rat(abs(u-v)*loads[n][0],1000)
            debit=bound(n,u,u,s,True,steady)+bound(n,v,v,-s,True,steady)
            f=0 if steady else bound(n,min(u,v),max(u,v),s,False,False)
            check(gain-debit>horizon*max(f,0))
            numbers.append(('wall',int(10**6*gain),int(10**6*debit),int(10**6*f),horizon))
        for n,(_,a,b,c,d) in guards.items():
            layer(n,b,a,False,False)
            layer(n,c,d,True,False)
        now=max([0]+[t for _,t in controls.values()])
        history={n:[(0,v)] for n,v in region.items()}
        for n,x,y in stages:
            lo,hi=region[n]
            check(lo<x<y<hi)
            layer(n,x,y,True,True)
            flow=bound(n,x,hi,1,False,True)
            cost=Rat((hi-x)*loads[n][1],1000)+sum(bound(n,x,hi,s,True,True) for s in [1,-1])
            check(flow<0<cost)
            duration=int(-1000*cost/flow)+1
            check(-flow*Rat(duration,1000)>cost)
            numbers.append(('stage',int(cost*10**6),int(-flow*10**6),duration,0))
            now+=Rat(duration,1000)
            region[n]=(lo,y)
            history[n].append((now,(lo,y)))
        for n,target,begin,end,high in tests:
            span=[v for t,v in history[n] if t<=begin][-1]
            l,h=project(voltage(span,guards[n][0]),False)
            check((l>=target if high else h<=target) and begin<=end<=horizon)
        allbands.append((tl,th,numbers,now))
    check(t0==t1 and allbands)
    return allbands

def export(name,bands,dest):
    text="""import Std
-- Upper bounds in micro-fC and micro-mA, time in ps for walls and fs for stages.
def wall (gain debit flow time : Int) : Bool :=
  decide (debit + max 0 flow * time < gain)
def stage (cost rate dt _unused : Int) : Bool :=
  decide (0 < rate ∧ 0 < dt ∧ cost*1000 < rate*dt)
"""
    for t,u,ns,_ in bands:
        calls=[k+' '+' '.join('('+str(x)+')' for x in nums) for k,*nums in ns]
        tag=f'band_{name}_{t}_{u}'
        text+=f'theorem {tag} : (\n  ' + ' &&\n  '.join(calls) + ') = true := by decide\n'
        text+=f'#print axioms {tag}\n'
    (dest/(name+'.lean')).write_text(text)

if __name__=='__main__':
    for case in sys.argv[2:]:
        bands=validate(Path('cases/'+case+'.net'),Path('cases/'+case+'.plan'),Path('evidence/'+case+'.jsonl'))
        print(case,len(bands),'bands',sum(len(row[2]) for row in bands),'inequalities, last sufficient stage by',
              float(max(row[-1] for row in bands)),'ps')
        if sys.argv[1]!='-': export(case,bands,Path(sys.argv[1]))
