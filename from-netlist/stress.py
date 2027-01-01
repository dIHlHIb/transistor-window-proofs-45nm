"""Challenge every unique terminal request of a verification using the second model."""
from pathlib import Path
import os,sys,ctypes as C,time,json
from bounds import oracle
import net,check

def probe(deck,certificate):
    start=time.monotonic()
    base=oracle(26000,3000,40)
    seen={}
    z,h=net.read(deck)
    def record(T,p,j,s,q,b):
        k=(*T,p,j,s,int(q),*b)
        if k not in seen:seen[k]=base(T,p,j,s,q,b)
        return seen[k]
    proof,_=net.load(certificate,16_000_000)
    check.verify(z,h,proof,record)
    w=Path(os.environ['BUILD'])
    lib=C.CDLL(str(w/'stress.so')).stress
    rows=(C.c_int*(len(seen)*13))(*(v for k,r in seen.items() for v in (*k,r)))
    result=(C.c_double*3)()
    rc=lib(os.fsencode(w/'equivalent.pm'),len(seen),rows,result)
    if rc:raise ValueError(rc)
    return dict(case=deck.stem,boxes=len(seen),calls=int(result[0]),
                current_slack=result[1],charge_slack=result[2],seconds=round(time.monotonic()-start,4))

if __name__=='__main__':
    for f in net.frozen()+[Path('extra.json')]:
        p=Path(sys.argv[1])/f.name
        if p.exists():print(json.dumps(probe(f,p)),flush=True)
