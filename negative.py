"""Adversarial changes. Do not use file hashes as a substitute for the tests."""
import json
from pathlib import Path
from check import Deck,Plan,certify
from run import saved,identity
from tempfile import TemporaryDirectory

def refused(tag,f):
    try: f()
    except (KeyError,ValueError,IndexError):
        print('rejected',tag)
        return
    raise RuntimeError('accepted '+tag)

def main():
    net=Path('cases/inv.net')
    src=net.read_text()
    hint=net.with_suffix('.plan')
    plan=hint.read_text()
    deck=Deck(src)
    p=Plan(deck,plan)
    ids=[identity(net),identity(hint)]
    saved_path=Path('evidence/inv.jsonl')
    good=saved(deck,p,saved_path,ids)
    tape={tuple(z[:-1]):z[-1] for z in good[0]['bounds']}
    def run(d,pl=plan):
        case=Deck(d)
        certify(case,Plan(case,pl),tape.__getitem__,[])
    run(src)
    run(src.replace('0 10 16','0 200 16'))  # still inside the guards
    refused('launch outside',lambda:run(src.replace('0 10 16','0 1020 16')))
    refused('closed wall',lambda:run(src,plan.replace('175 200','200 200')))
    refused('reversed supply',lambda:run(src.replace('970 1030','1030 970')))
    refused('off-grid shift',lambda:run(src.replace('offset 25','offset 26')))
    refused('missing source',lambda:run(src.replace('Y A 0','Y A typo')))
    refused('higher capacitance',lambda:run(src.replace('16 20','16 200')))
    refused('ramp after observation',lambda:run(src.replace('up 12','up 116')))
    refused('too early',lambda:run(src.replace('85 115','15 115')))
    refused('1 mV stricter',lambda:run(src.replace('200 85','199 85')))
    refused('dynamic gate with missing stamp',lambda:run(src.replace('Y A 0','Y Y 0')))
    refused('reversed terminal roles',lambda:run(src.replace('Y A 0','0 A Y')))
    with TemporaryDirectory(dir='.') as d:
        path=Path(d)/'damaged.jsonl'
        def corrupt(fn):
            rows=json.loads(json.dumps(good))
            fn(rows)
            path.write_text(''.join(json.dumps(r)+'\n' for r in rows))
            saved(deck,p,path,ids)
        refused('temperature hole',lambda:corrupt(lambda r:r.pop(5)))
        refused('omitted hot end',lambda:corrupt(lambda r:r.pop()))
        refused('stale digest',lambda:corrupt(lambda r:r[0]['id'].reverse()))
        refused('missing charge term',lambda:corrupt(lambda r:r[0]['bounds'].pop(0)))
        refused('duplicate term',lambda:corrupt(lambda r:r[0]['bounds'].append(r[0]['bounds'][0])))
        refused('widened upper bound',lambda:corrupt(lambda r:r[0]['bounds'][0].__setitem__(-1,5000000)))
        refused('changed sum',lambda:corrupt(lambda r:r[-1]['trace'][0].__setitem__(-1,0)))
if __name__=='__main__': main()
