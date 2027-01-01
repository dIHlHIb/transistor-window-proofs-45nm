"""Coverage and replay. Optional interval regeneration, AD challenge and Lean export."""
from export import *
import argparse,csv
C=ctypes.c_int
D=ctypes.c_double
def coverage(cases):
    # Each elementary tile must fit inside a single same-polarity
    # covering rectangle. Explicit inequalities include every shared boundary.
    for bit in (0,1):
        rects=[row[1:] for row in cases if row[0]==bit]
        xs=sorted({970,1030,*[x for r in rects for x in r[:2]]})
        ys=sorted({0,85,*[x for r in rects for x in r[2:]]})
        for x,X in zip(xs,xs[1:]):
            for y,Y in zip(ys,ys[1:]):
                need(any(a<=x<X<=b and l<=y<Y<=h for a,b,l,h in rects),'missing',bit,x,X,y,Y)
class Interval:
    def __init__(self,w):
        self.f=ctypes.CDLL(str(w/'cover.so')).certify
        self.f.argtypes=[ctypes.POINTER(C),C,C,ctypes.POINTER(C)]
    def __call__(self,k,u):
        rec=(C*3)()
        need(self.f((C*12)(*k),u,5000,rec)==1 and rec[1]>0 and rec[2]<=u,k,u,list(rec))
def stress(p,w):
    f=ctypes.CDLL(str(w/'stress.so')).stress
    f.argtypes=[ctypes.c_char_p,C,ctypes.POINTER(C),ctypes.POINTER(D)]
    from array import array
    v=array('i')
    for k,r in p.db.items():v.extend((*k,r))
    results=(D*3)()
    need(v.itemsize==4)
    need(f(os.fsencode(w/'equivalent.pm'),len(p.db),(C*len(v)).from_buffer(v),results)==0)
    need(min(results)>0,'challenge',list(results))
    print('AD samples',int(results[2]),'minimum micro-unit margins',*results[:2],flush=True)
def main():
    opt=argparse.ArgumentParser()
    for a in ['fresh','stress','lean']:opt.add_argument('--'+a,action='store_true')
    opt.add_argument('--csv',help='write per-band counts and margins')
    opt.add_argument('--jobs',default='jobs.txt')
    opt.add_argument('--data',default='evidence')
    args=opt.parse_args()
    path=Path(args.data)
    if args.fresh or args.stress or args.lean:w=Path(os.environ['BUILD'])
    rows=[list(map(int,l.split()))[:5] for l in Path(args.jobs).read_text().splitlines() if l and not l.startswith('#')]
    coverage(rows)
    verify=Interval(w) if args.fresh else None
    report=[['data','min_mV','max_mV','min_C','max_C','from_fs','margin_mV','steps','requests','leaves','kernel_checks']]
    total=[0]*3
    smallest=[1000,1000]
    for i,row in enumerate(rows):
        name='-'.join(map(str,row))
        p=run(path/(name+'.gz'),verify)
        need(p.case==row)
        active=[r[2] for r in p.trace if r[1]>90000]
        need(active and min(active)>=0,'logic',min(active))
        smallest[p.bit]=min(smallest[p.bit],min(active))
        counts=[len(p.used),p.leaves,len(p.checks)+len(active)]
        first=max((r[1] for r in p.trace if r[2]<0),default=-100000)
        report.append([*row,first,min(active),len(p.trace),*counts])
        total=[a+b for a,b in zip(total,counts)]
        print(name,'min margin',min(active),'mV, calls leaves checks',*counts,flush=True)
        if args.stress:stress(p,w)
        if args.lean:export(p,w/('Tape%d.lean'%i))
    if args.csv:
        with open(args.csv,'w') as f:csv.writer(f,lineterminator='\n').writerows(report)
    print('complete from 90 to 100 ps. Minimum mV by bit',smallest,'totals',*total)
if __name__=='__main__':main()
