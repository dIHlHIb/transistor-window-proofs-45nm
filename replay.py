"""Offline verification with saved interval answers. Run from this directory."""
from pathlib import Path
from hashlib import sha256
import sys
from check import Deck,Plan,need
from run import identity,saved,report
from audit import validate,export
import negative

def files():
    for manifest in ('SHA256SUMS','FROZEN.sha256','EXTRA.sha256'):
        for line in Path(manifest).read_text().splitlines():
            expected,filename=line.split('  ',1)
            need(sha256(Path(filename).read_bytes()).hexdigest()==expected,filename+' changed')

def main():
    files()
    out=Path(sys.argv[1]) if len(sys.argv)>1 else None
    if out: out.mkdir(exist_ok=True,parents=True)
    n=0
    for item in ('inv','nand2','nor2','tg','read6'):
        path=Path('cases')/(item+'.net')
        hint=path.with_suffix('.plan')
        deck=Deck(path.read_text())
        p=Plan(deck,hint.read_text())
        log=Path('evidence')/(item+'.jsonl')
        records=saved(deck,p,log,[identity(path),identity(hint)])
        report(records,item)
        bands=validate(path,hint,log)
        need(len(bands)==17,'wrong band count')
        n+=sum(len(z[2]) for z in bands)
        if out: export(item,bands,out)
    print(n,'local inequalities recomputed from saved device bounds')
    from review.receipts import verify, false_decks
    from review import errors
    verify()
    false_decks()
    from propose import suggest
    source=Path('cases/inv.net')
    inv=Deck(source.read_text())
    proposal=suggest(inv)
    report(saved(inv,Plan(inv,proposal),Path('extra/auto.jsonl'),
                 [identity(source),sha256(proposal.encode()).hexdigest()]),'auto inverter')
    negative.main()
    print('PASS with saved bounds only. No card evaluation or Lean run in this command.')

if __name__=='__main__': main()
