"""Additional mode to certify all threshold contacts through the deck horizon."""
from pathlib import Path
import sys,json,time,signal
from bounds import Circuit,Slab,Lost,oracle
import check,net,plan,window

def extend(z,p,call,max_step):
    for V,rows in p['bands']:
        c=Circuit(z,V,tuple(z['temp']),call)
        t,g,k=rows[-1]
        prev,_,prior=rows[-2]
        last=Slab(c,prev,t,g)
        x=[last.upper(i,k[i]) for i in c.sides]
        speed=[(a-b)*1000//(t-prev) for a,b in zip(k,prior)]
        while t<z['limit']*1000:
            dt=max_step
            while True:
                end=min(t+dt,z['limit']*1000)
                try:
                    g,k,x,speed=plan.sketch(c,t,end,k,x,speed)
                    break
                except Lost as e:
                    if dt<=125:raise Lost(f'{V} at {t} fs {e}')
                    dt//=2
            rows.append([end,g,k])
            t=end

def stable(z,p):
    # Called only after complete verification of p including every outer box.
    out=[]
    H=1000*z['limit']
    for name,v,lo,first in p['fs']:
        j=2*list(z['nodes']).index(name)
        falling=z['nodes'][name][0]
        last=first
        for V,rows in p['bands']:
            net.need(rows[-1][0]==H,'horizon')
            for t,g,_ in rows:
                if (V[1]+g[j]>=v if falling else -g[j+1]<=v):last=max(last,t)
        if last>=H:raise Lost(f'no final stable interval at {name} {v} mV')
        out.append([name,v,lo,last])
    return out

def run(mode,deck,short,full,budget=870):
    start=time.monotonic()
    signal.signal(signal.SIGALRM,window.timeout)
    signal.alarm(budget)
    try:
        z,h=net.read(deck)
        call=oracle(26000,3000,40)
        if mode in ('extend','refine'):
            p,_=net.load(short,16_000_000)
            check.verify(z,h,p,call)
            extend(z,p,call,1000 if mode=="refine" else 2000)
        elif mode=='check':
            p,_=net.load(full,16_000_000)
        else:raise ValueError(mode)
        stats=check.verify(z,h,p,call)
        result=stable(z,p)
        if mode in ('extend','refine'):
            raw=json.dumps(p,separators=(',',':'))+'\n'
            net.need(len(raw)<=16_000_000,'size')
            with full.open('x') as f:f.write(raw)
        return dict(case=deck.stem,status='PROVED',all_fs=result,through_fs=z['limit']*1000,
                    **stats,seconds=round(time.monotonic()-start,4))
    except (ValueError,OSError,Lost,OverflowError,RecursionError,TypeError) as e:
        return dict(case=deck.stem,status='UNKNOWN',step='extension',reason=str(e),
                    seconds=round(time.monotonic()-start,4))
    finally:
        signal.alarm(0)

def suite(mode,initial,folder,log):
    if mode in ('extend','refine'):folder.mkdir()
    for f in net.frozen():
        a=run(mode,f,initial/f.name,folder/f.name)
        print(json.dumps(a),file=log,flush=True)

if __name__=='__main__':
    mode=sys.argv[1]
    if len(sys.argv)==4:suite(mode,Path(sys.argv[2]),Path(sys.argv[3]),sys.stdout)
    else:
        a=run(mode,*map(Path,sys.argv[2:]))
        print(json.dumps(a))
        sys.exit(0 if a['status']=='PROVED' else 2)
