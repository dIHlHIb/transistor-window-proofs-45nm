"""One uniform smaller-step retry for any failed extension. Recheck from scratch."""
from pathlib import Path
import json
from net import frozen
from results import records
from hold import run
if __name__=='__main__':
    results=records('hold-extend')
    with open('retry.log','x') as out:
        for f in frozen():
            if results[f.stem]['status']=='PROVED':continue
            row={}
            for mode in ('refine','check'):
                row[mode]=run(mode,f,Path('proofs')/f.name,Path('full')/f.name)
                print(row[mode],flush=True)
                if row[mode]['status']!='PROVED':break
            print(json.dumps(row),file=out,flush=True)
