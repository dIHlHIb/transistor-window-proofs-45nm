"""Run one case, using one fresh library image per temperature band."""
from pathlib import Path
import ctypes as ct
import hashlib,json,os,sys,time,shutil
from check import Deck, Plan, certify, need

def identity(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def bands(deck,width):
    a,b=deck.temp
    if a==b: return [(a,b)]
    return [(l,min(b,l+width)) for l in range(a,b,width)]

class Oracle:
    def __init__(self,t,limit,log):
        self.cache={}
        self.t=t
        self.limit=limit
        self.log=log
        os.environ['TL'],os.environ['TH']=map(str,t)
        self.lib=ct.CDLL(str(Path(os.environ['BUILD']).resolve()/'device.so'))
        self.lib.upper.argtypes=[ct.c_int]*8+[ct.POINTER(ct.c_int)]
        self.lib.count_eval.restype=ct.c_long
        self.lib.why.restype=ct.c_char_p
    def __call__(self,key):
        if key in self.cache: return self.cache[key]
        need(time.monotonic()<self.limit,'time limit')
        pol,j,sign,q,*edges,level=key
        n=(1800,10000,60000)[level]
        tol=((18000,4500,1000) if q else (2000,250,25))[level]
        v=self.lib.upper(*self.t,pol,j,sign,q,n,tol,(ct.c_int*6)(*edges))
        need(v<2147483647,str(key)+' '+str(self.lib.why()))
        self.cache[key]=v
        self.log.append([*key,v])
        return v

def saved(deck,plan,path,ids):
    records=[json.loads(line) for line in path.read_text().splitlines()]
    l,h=deck.temp
    need(records,'no bands')
    for i,r in enumerate(records):
        need(r['id']==ids and r['band'][0]==l and l<=r['band'][1]<=h
             and (i==0 or l<r['band'][1]),'binding/temperature')
        l=r['band'][1]
        need(all(len(z)==12 and all(type(v) is int for v in z) for z in r['bounds']),'bound format')
        tape={tuple(z[:-1]):z[-1] for z in r['bounds']}
        need(len(tape)==len(r['bounds']) and all(type(z) is int for z in tape.values()),'bad tape')
        trace=[]
        used=set()
        def use(key):
            used.add(key)
            return tape[key]
        certify(deck,plan,use,trace)
        need(used==set(tape) and trace==r['trace'],'trace mismatch')
    need(l==h,'temperature gap')
    return records

def report(records,tag):
    finish=max([0]+[row[-1] for r in records for row in r['trace'] if row[0]=='drop'])
    gap=min(row[-1] for r in records for row in r['trace'] if row[0] in ('return','guard'))
    print(tag,len(records),'bands',sum(r['calls'] for r in records),'evaluations',
          finish,'fs latest stage',gap,'micro-fC smallest wall surplus',flush=True)

def main():
    if len(sys.argv)<4: raise SystemExit('run.py prove|saved|trial circuit.net out.jsonl [band width]')
    mode,net,out=sys.argv[1:4]
    path=Path(net)
    hint=path.with_suffix('.plan')
    source=path.read_bytes()
    deck=Deck(source.decode())
    if hint.exists():
        proposal=hint.read_bytes()
    else:
        from propose import suggest
        proposal=suggest(deck).encode()
    ids=[hashlib.sha256(b).hexdigest() for b in (source,proposal)]
    plan=Plan(deck,proposal.decode())
    dst=Path(out)
    if mode=='saved':
        report(saved(deck,plan,dst,ids),'SAVED ONLY')
        return
    need(mode in ('prove','trial'),'unknown command')
    width=int(sys.argv[4]) if len(sys.argv)>=5 else 5
    need(1<=width<=85,'band width')
    work=bands(deck,width)
    index=0
    start=time.monotonic()
    if len(sys.argv)>5:
        index=int(sys.argv[5])
        start=float(sys.argv[6])
    need(shutil.disk_usage('.').free>=4_000_000_000,'disk floor')
    tape,trace=[],[]
    trial=mode=='trial'
    if trial: index=len(work)-1
    oracle=Oracle(work[index],start+200,tape)
    try:
        certify(deck,plan,oracle,trace)
    except Exception:
        print('failed on',work[index],'calls',oracle.lib.count_eval(),'trace',trace,flush=True)
        raise
    elapsed=time.monotonic()-start
    record=dict(id=ids,band=work[index],bounds=tape,trace=trace,
                calls=oracle.lib.count_eval(),seconds=round(elapsed,4))
    if trial:
        print('TRIAL',work[index],trace,record['calls'],'calls',elapsed,'s')
        return
    with dst.open('a' if index else 'x') as f:
        print(json.dumps(record,separators=(',',':')),file=f)
    print(path.stem,*work[index],record['calls'],round(elapsed,3),flush=True)
    if index+1<len(work):
        os.execv(sys.executable,[sys.executable,'-B',sys.argv[0],mode,net,out,str(width),str(index+1),str(start)])
    rec=saved(deck,plan,dst,ids)
    need(time.monotonic()-start<=200,'over 200 s')
    report(rec,'PROVED')
    print('total s',round(time.monotonic()-start,3))

if __name__=='__main__':
    try: main()
    except Exception as e:
        print('UNKNOWN',e,file=sys.stderr)
        sys.exit(2)
