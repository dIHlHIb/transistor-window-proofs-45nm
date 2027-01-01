"""PROVED requires fresh interval checks in all modes."""
import argparse,json,os,signal,sys,tempfile,time
from pathlib import Path
import check,net
from bounds import oracle,Lost

def timeout(*_):
    raise TimeoutError('proof budget')

def run(mode,path,file):
    t=time.monotonic()
    signal.signal(signal.SIGALRM,timeout)
    signal.alarm(870)
    stage='deck'
    try:
        z,h=net.read(path)
        stage='device library'
        call=oracle(26000,3000,40)
        if mode=='prove':
            stage='generation'
            import plan
            proof=plan.generate(z,h,call)
        else:
            stage='certificate syntax'
            proof,_=net.load(file,16_000_000)
        generated=time.monotonic()-t
        stage='verification'
        stats=check.verify(z,h,proof,call)
        if mode=='prove':
            stage='certificate output'
            raw=json.dumps(proof,separators=(',',':'))+'\n'
            net.need(len(raw)<=16_000_000,'certificate size')
            with Path(file).open('x') as f:f.write(raw)
        stats.update(visits=call.visits,requests=call.cache_info().misses,
                     generate_s=round(generated,4) if mode=='prove' else 0)
        return dict(case=path.stem,status='PROVED',fs=proof['fs'],**stats,seconds=round(time.monotonic()-t,4))
    except (ValueError,TypeError,Lost,OSError,OverflowError,RecursionError) as e:
        return dict(case=path.stem,status='UNKNOWN',step=stage,reason=str(e),seconds=round(time.monotonic()-t,4))
    finally:
        signal.alarm(0)

def through(mode,deck,full):
    """One command for all contacts, including one automatic smaller-step retry."""
    import hold
    if mode=='check-all':return hold.run('check',deck,None,full)
    start=time.monotonic()
    def elapsed():return time.monotonic()-start
    tries=[]
    try:
        with tempfile.TemporaryDirectory(dir=os.environ.get('BUILD','.')) as folder:
            initial=Path(folder)/'first.json'
            a=run('prove',deck,initial)
            if a['status']!='PROVED':return a
            for action in ('extend','refine'):
                remaining=int(870-elapsed())
                if remaining<1:raise TimeoutError('proof budget')
                r=hold.run(action,deck,initial,full,budget=remaining)
                if r['status']=='PROVED':
                    return dict(r,fs=a['fs'],attempts=tries+[action],seconds=round(elapsed(),4))
                tries.append([action,r['reason']])
        return dict(r,attempts=tries,seconds=round(elapsed(),4))
    except OSError as e:
        return dict(case=deck.stem,status='UNKNOWN',step='full path',reason=str(e),
                    attempts=tries,seconds=round(elapsed(),4))

if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('mode',choices=['prove','check','prove-all','check-all'])
    ap.add_argument('deck',type=Path)
    ap.add_argument('certificate',type=Path)
    a=ap.parse_args()
    command=through if a.mode.endswith("-all") else run
    answer=command(a.mode,a.deck,a.certificate)
    print(json.dumps(answer))
    sys.exit(0 if answer['status']=='PROVED' else 2)
