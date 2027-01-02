from decimal import Decimal
import csv,sys
from pathlib import Path
from finish import Q,I,require,allcases

def compare(folder):
    folder=Path(folder)
    point,whole,*_=allcases(folder,False)
    rows=list(csv.DictReader((folder/'sim.csv').read_text().splitlines()))
    expected=[(m,n) for m in ['trap','BDF2','RK4'] for n in [20,40,80,160,320,640] if m!='RK4' or n>=320]
    require([(r['method'],int(r['N'])) for r in rows]==expected,'simulator coverage')
    print('method steps printed_ps point_distance_ps point_error_ppm whole_distance_ps')
    for row in rows:
        name=row['method']
        num=int(row['N'])
        if row['mean_ps']=='failed':
            print(name,num,'failed')
            continue
        v=Q(Decimal(row['mean_ps']))
        def miss(b):
            return max(Q(0),v-b.b)+min(Q(0),v-b.a)
        def show(x):
            return f'{float(x):.6f}'
        print(name,num,row['mean_ps'],show(miss(point)),((v-point)*1000000/point).string(4),show(miss(whole)))
if __name__=='__main__':
    compare(sys.argv[1] if len(sys.argv)>1 else 'results')
