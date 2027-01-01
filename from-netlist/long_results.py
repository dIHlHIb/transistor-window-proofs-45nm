"""Score the separately checked full-horizon question in EXTEND.md."""
from pathlib import Path
import json,sys
from net import frozen,need
from results import records
a,b=records('hold-extend'),records('hold-check')
first=records('generate')
retried=[]
if '--initial' not in sys.argv:
    for line in Path('retry.log').read_text().splitlines():
        row=json.loads(line)
        name=row['refine']['case']
        need(a[name]['status']=='UNKNOWN','only retry unsuccessful extensions')
        cost=a[name]['seconds']
        a[name]=row['refine']
        a[name]['seconds']+=cost
        if 'check' in row:b[name]=row['check']
        retried.append(name)
print('''# All contacts through 500 ps

The columns for each threshold show [floor, latest] in ps.
After the later endpoint, the output stays strictly on the new side
through 500 ps. The last ratio is the larger of the two latest times
divided by their respective slowest first crossings found. Cost includes
reading and verifying the short proof, extending it and verifying the
long proof. A separate fresh verification follows.

| Cell | 300 mV | 700 mV | Upper ratio | Extend s | Recheck s |
|---|---:|---:|---:|---:|---:|''')
count=0
worst=0
for f in frozen():
    name=f.stem
    p=a[name]
    q=b[name]
    if p['status']!='PROVED':
        print(f"| {name} | UNKNOWN | {p['reason']} | — | {p['seconds']} | — |")
        continue
    need(q['status']=='PROVED' and q['through_fs']==p['through_fs']==500000,'missing recheck')
    need(q['all_fs']==p['all_fs'],'different verification')
    w=json.loads((Path('witnesses')/f.name).read_text())
    windows=[]
    excess=[]
    for r,start in zip(p['all_fs'],first[name]['fs'],strict=True):
        k,u,l,h=r
        need(r[:3]==start[:3] and h>=start[-1],'first differs')
        slow=next(z['trap'][-1] for z in w['bounds'] if z['goal']=='slow' and z['output']==[k,u])
        excess.append(h/1000/slow)
        windows.append(f'[{l/1000:g}, {h/1000:g}]')
    x=max(excess)
    count+=x<=1.6
    worst=max(worst,x)
    print(f"| {name} | {windows[0]} | {windows[1]} | {x:.4f} | {p['seconds']:.3f} | {q['seconds']:.3f} |")
print(f'\n{count}/12 met the extended goal. Worst upper ratio among completed proofs was {worst:.6f}.')

if retried:
    print('\nThe extension cost includes the first unsuccessful attempt for '+', '.join(retried)+'.')
    print('See the [initial table](FIRST_EXTENSION.md) and the [uniform retry](retry.log).')
