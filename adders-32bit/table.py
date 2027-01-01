"""Re-evaluate the published MSB case using exact decimal table entries."""
import csv,sys
from fractions import Fraction as F
from pathlib import Path
with Path(sys.argv[1]).open() as data:
    table={}
    for r in csv.DictReader(data):
        key=(r['gate'],int(r['fanout']),int(r['pin']),int(r['rising_input']),int(r['slew']))
        if key in table:raise ValueError("duplicate")
        table[key]=(F(r['delay']),F(r['out_slew']))
if len(table)!=364:raise ValueError("size")
a,b=[table['N',2,p,1,8000] for p in [0,1]]
for (d,s),(l,h,u,v) in zip([a,b],[(472,784,1350,2900),(600,836,980,2160)]):
    if not(l<=d<=h and u<=s<=v):raise ValueError("first stage")
t=4000+max(a[0],b[0])
s=max(a[1],b[1])
last={}
for k,(lo,hi) in enumerate([(306,342),(408,456),(490,546),(556,624),(610,690),(660,752)],1):
    last[500*k]=table['N',0,0,0,500*k][0]
    if not lo<=last[500*k]<=hi:raise ValueError('final stage')
x=int(s//500)*500
y=t+last[x]+(s-x)*(last[x+500]-last[x])/500
print('exact table arrival',y,'ps')
print('decimal',float(y),'ps. Lower bound on miss',float(5604-y),'ps')
if not 5334<y<F("5334.94"):raise ValueError('prediction')
