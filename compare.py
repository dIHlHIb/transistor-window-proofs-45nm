"""Exact repeatability check, independent of the wall clock."""
from pathlib import Path
import json,sys
for item in ('inv','nand2','nor2','tg','read6'):
    def load(folder):
        rows=[json.loads(s) for s in (Path(folder)/(item+'.jsonl')).read_text().splitlines()]
        for r in rows: del r['seconds']
        return rows
    if load('evidence')!=load(sys.argv[1]): raise ValueError('different tape '+item)
    print('same bounds, counts and trace',item)
