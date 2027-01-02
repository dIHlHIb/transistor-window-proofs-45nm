"""Uniform timing from the true section, and error of repeating a printed clock."""
import csv, sys
from pathlib import Path
from finish import Q, iv, I, allcases, datafile, require, certify

def report(folder):
    folder=Path(folder)
    point,whole,_,_,der=allcases(folder,False)
    h,(t,_,_)=datafile(folder/'family.hex')
    *_,(k1,k2,_,_)=certify(folder/'family.hex',False)
    k=max(k1,k2)
    speed=h[6]*t[1].mag()+h[7]*t[2].mag()
    cap=2*speed/(1-k)
    require(cap<Q('88.2') and k<Q('.281') and k**3<Q('.0222'),'phase limit')
    # The start on the exact binary section has distance at most two.
    # A full rising return uses three flights.
    window=cap*k**(3*12)/24
    require(window<Q('1e-18'),'window')
    print('flight Lipschitz bound ps',iv(speed).string())
    print('all cycle counts phase cap ps',iv(cap).string())
    print('true 24-cycle mean error after 12 full returns < 1e-18 ps')
    # Include both the exact decimal target and binary simulation supply.
    change=sum((s.mag()*abs(a-b) for s,a,b in zip(der,h[:2],(Q('.17'),Q(0)))),Q(0))
    P=I(point.a-change,point.b+change)
    require(P.a>Q('853239.732') and P.b<Q('853239.747'),'combined nominal')
    require(whole.a>Q('852995.036') and whole.b<Q('853484.518'),'uniform period')
    print('printed clock times 1000 minus exact elapsed from any section start (ns)')
    with (folder/'sim.csv').open() as fh:
        rows=list(csv.DictReader(fh))
    for row in rows:
        if row['mean_ps']=='failed' or row['method']=='RK4':continue
        label=row['method']
        N=int(row['N'])
        error=(Q(row['mean_ps'])-P)+I(-cap,cap)/1000
        print(label,N,error.string(6))
        require(error.a>0,'clock')
        if N==640:
            require(error.a>Q('5.64' if label=='trap' else '22.59'),'fine clock')
            require(error.b<Q('5.84' if label=='trap' else '22.79'),'fine clock upper')
if __name__=='__main__':
    report(sys.argv[1] if len(sys.argv)>1 else 'results')
