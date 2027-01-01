"""Write literal profile for the timing theorem, including the tail check."""
import sys
from pathlib import Path
rows=[tuple(map(int,r.split())) for r in Path(sys.argv[1]).read_text().splitlines()]
if len(rows)!=2001:raise ValueError("length")
for j,(t,x,y) in enumerate(rows):
    if t!=4*j or not (60<=min(x,y)<=max(x,y)<=1075):raise ValueError("domain")
    if t>=4568 and (x,y)!=(60,60):raise ValueError("tail")
with Path(sys.argv[2]).open('w') as out:
    print('namespace Addition.Profile',file=out)
    for i,n in [(1,'low'),(2,'high')]:
        data=''.join('%04d'%r[i] for r in rows if r[0]<4568)
        print('def',n,': String := "'+data+'"',file=out)
    print('end Addition.Profile',file=out)
