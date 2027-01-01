"""Run serial proof, second simulation and fresh replay as one scheduled job."""
import json,time,sys
from pathlib import Path
import net,window,search

def save(f,r):
    line=json.dumps(r)
    print(line,file=f,flush=True)
    print(line,flush=True)

def main():
    suite=net.frozen()
    extra=Path('extra.json')
    directory=Path('proofs')
    directory.mkdir()
    with open('generate.log','x') as log:
        for deck in suite+[extra]:
            save(log,window.run('prove',deck,directory/deck.name))
    with open('audit.log','x') as log:
        for deck in suite:
            t=time.monotonic()
            p=Path('witnesses')/deck.name
            r=search.audit(deck,json.loads(p.read_text()))
            p.write_text(json.dumps(r,indent=1)+'\n')
            save(log,dict(case=deck.stem,seconds=round(time.monotonic()-t,4),
                          crossings=[b['rk'][-1] for b in r['bounds']]))
    with open('replay.log','x') as log:
        for deck in suite+[extra]:
            path=directory/deck.name
            if path.exists():save(log,window.run('check',deck,path))

    import stress
    with open("stress.log","x") as log:
        for deck in suite+[extra]:
            path=directory/deck.name
            if path.exists():save(log,stress.probe(deck,path))

    import hold
    for mode in ('extend','check'):
        with open('hold-'+mode+'.log','x') as log:
            hold.suite(mode,directory,Path('full'),log)

if __name__=='__main__':main()
