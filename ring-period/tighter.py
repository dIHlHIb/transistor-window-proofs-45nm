"""Post-review nonlinear solve control. No second integrator in this test."""
import csv, sys
from pathlib import Path
from finish import Q, allcases, require
folder=Path(sys.argv[1] if len(sys.argv)>1 else 'results')
point=allcases(folder,False)[0]
def read(name):
    with (folder/name).open() as f:
        a=[x for x in csv.DictReader(f) if x['method']!='RK4']
    require([(x['method'],int(x['N'])) for x in a]==
            [(m,n) for m in ('trap','BDF2') for n in (20,40,80,160,320,640)],'coverage')
    return a
changes=[]
for a,b in zip(read('sim.csv'),read('tight.csv')):
    require(a['h_ps']==b['h_ps'],'step')
    require(Q(b['max_residual_fC'])<Q('2e-15'),'tight residual')
    require(Q(b['mean_ps'])>point.b,'miss')
    changes.append(abs(Q(a['mean_ps'])-Q(b['mean_ps'])))
require(max(changes)<Q('5e-7'),'change')
with (folder/'fine.csv').open() as f:
    fine={(x['method'],int(x['N'])):Q(x['mean_ps']) for x in csv.DictReader(f)}
require(list(fine)==[(m,n) for m in ('trap','BDF2') for n in (5120,10240,20480,40960)],'fine coverage')
inside=[key for key,v in fine.items() if point.a<=v<=point.b]
require(inside==[('trap',20480),('trap',40960),('BDF2',40960)],'fine decisions')
require(all(v>point.b for key,v in fine.items() if key not in inside),'fine side')
print('Fine grid inside the point interval:',*(f'{m} {n}' for m,n in inside))
print('All twelve tighter solves still high. Maximum printed change in ps', float(max(changes)))
