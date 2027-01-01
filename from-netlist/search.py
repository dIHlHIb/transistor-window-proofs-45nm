"""Point simulations only. Save every extremizing input and refinements."""
import ctypes as C
import random, os, json, sys, time
from pathlib import Path
import net

build = Path(os.environ['BUILD'])
os.environ["NORMALIZED_CARD"]=str(build/"equivalent.pm")
F,I=C.c_double,C.c_int
def library(name):
    fn=C.CDLL(str(build/(name+'.so'))).trajectory
    fn.argtypes=[I,I,C.POINTER(I),C.POINTER(F),F,F,I,F,C.POINTER(F)]
    fn.restype=I
    return fn

def task(z):
    names=list(z['nodes'])
    n,m=len(names),len(z['mos'])
    ids={'0':-1,'V':-2}|{k:i for i,k in enumerate(names)}
    for k,(a,b,t) in z['inputs'].items():
        ids[k]=-1-a if not t else -10-2*t-a
    pins=(I*(4*m))(*(t for p,d,g,s in z['mos'] for t in (int(p=='p'),ids[d],ids[g],ids[s])))
    ranges=[z['rail'],z['temp']]+[v[1:3] for v in z['nodes'].values()]+[z['shift']]*m
    targets=[(k,l) for k,v in z['outputs'].items() for l in v[1:]]
    def run(fn,w,step):
        if not (len(w)==len(ranges) and all(l<=x<=h for x,(l,h) in zip(w,ranges))):raise ValueError(w)
        rail,temp,*r=w
        x=[(rail-d if b else d)*.001 for (b,*_),d in zip(z['nodes'].values(),r)]
        args=(F*(2*n+m))(*x,*(v[3] for v in z['nodes'].values()),*(a*.001 for a in r[n:]))
        count=round(z['limit']/step)
        out=(F*(n*(count+1)))()
        rc=fn(n,m,pins,args,rail*.001,temp,count,step,out)
        if rc:raise RuntimeError((rc,w))
        crossings=[]
        for k,l in targets:
            j=ids[k];sign=1-2*z['nodes'][k][0]
            i=next(i for i in range(j+n,len(out),n) if (out[i]*1000-l)*sign>=0)
            crossings.append((i//n-1+(l*.001-out[i-n])/(out[i]-out[i-n]))*step)
        return crossings
    return targets,ranges,run

def search(f):
    z,h=net.read(f)
    goals,ranges,run=task(z)
    trap=library('transient')
    rng=random.Random(1231)
    samples={}
    def sim(w):
        t=tuple(w)
        if t not in samples:samples[t]=run(trap,t,.5)
        return samples[t]
    for i in range(192):
        sim([rng.choice(a) if i%2 else rng.uniform(*a) for a in ranges])
    for j in range(len(goals)):
        for s in (-1,1):
            score=lambda w:s*sim(w)[j]
            for w in sorted(samples,key=score)[-2:]:
                for r in range(2):
                    order=list(range(len(ranges)))
                    rng.shuffle(order)
                    for k in order:
                        l,u=ranges[k]
                        w=max([w]+[w[:k]+(v,)+w[k+1:] for v in (l,u,(l+u)*.5)],key=score)
    result=dict(sha256=h,count=len(samples),bounds=[])
    for j,g in enumerate(goals):
        for name,op in [('fast',min),('slow',max)]:
            w=op(samples,key=lambda x:samples[x][j])
            times=[sim(w)[j]]+[run(trap,w,t)[j] for t in (.125,.03125)]
            result['bounds'].append(dict(output=list(g),goal=name,w=w,trap=times))
    return result

def audit(f,result):
    z,h=net.read(f)
    if h!=result['sha256']:raise ValueError(h)
    goals,ranges,run=task(z)
    rk=library('rk')
    for b in result['bounds']:
        j=goals.index(tuple(b['output']))
        b['rk']=[run(rk,b['w'],t)[j] for t in (.125,.03125)]
    return result

if __name__=='__main__':
    mode,out=sys.argv[1:]
    folder=Path(out)
    folder.mkdir(exist_ok=True)
    for f in net.frozen():
        start=time.monotonic()
        path=folder/f.name
        if mode=='search':result=search(f)
        elif mode=='audit':result=audit(f,json.loads(path.read_text()))
        else:raise ValueError(mode)
        path.write_text(json.dumps(result,indent=1)+'\n')
        print(f.stem,result['count'],*[round(b.get('rk',b['trap'])[-1],5) for b in result['bounds']],
              round(time.monotonic()-start,2),'s',flush=True)
    # Optional single-process scheduling for a new experiment.
    if mode=='search' and folder==Path('witnesses') and (build/'run-batch.flag').is_file():
        from contextlib import redirect_stdout
        import batch
        with (build/'progress.log').open('x') as log, redirect_stdout(log):
            batch.main()
