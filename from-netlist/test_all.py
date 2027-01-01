"""Full-path interface checks using a small deck and a forced search failure."""
import json,os,tempfile
from pathlib import Path
from unittest.mock import patch
import hold,window
from net import need
from bounds import Lost

def main(base):
    deck=Path('cases/INV.json')
    first=Path('proofs/INV.json')
    want=Path('full/INV.json')
    target=base/'new.json'
    result=window.through('prove-all',deck,target)
    need(result['status']=='PROVED' and target.read_bytes()==want.read_bytes(),'regeneration')
    print('regenerated INV full path, byte identical')
    check=window.through('check-all',deck,target)
    need(check['status']=='PROVED' and check['all_fs']==result['all_fs'],'replay')
    print('full readout checked',check['all_fs'])
    short=window.through('check-all',deck,first)
    need(short['status']=='UNKNOWN' and short['reason']=='horizon','short accepted')
    print('refused short path as full')
    p=json.loads(target.read_text())
    p['bands'][-1][1][-1][2][0]-=10000000
    target.write_text(json.dumps(p))
    bad=window.through('check-all',deck,target)
    need(bad['status']=='UNKNOWN','false last row accepted')
    print('refused last row',bad['reason'])
    real=hold.extend
    def fail_once(z,p,call,step):
        if step==2000:raise Lost('injected failure for control flow test')
        real(z,p,call,step)
    alt=base/'alternate.json'
    with patch.object(hold,'extend',fail_once):
        retry=window.through('prove-all',deck,alt)
    need(retry['status']=='PROVED' and retry['attempts'][-1]=='refine','retry')
    need(window.through('check-all',deck,alt)['status']=='PROVED','refined proof')
    print('forced failure in proposal only, automatic retry verified')

if __name__=='__main__':
    with tempfile.TemporaryDirectory(dir=os.environ['BUILD']) as folder:main(Path(folder))
