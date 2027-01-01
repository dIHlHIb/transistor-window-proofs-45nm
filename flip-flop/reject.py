"""Small negative controls. Change a single premise, expect refusal."""
from check import *
from io import StringIO
def reject(label,fn):
    try:fn()
    except (ValueError,KeyError,StopIteration):
        print('rejected',label)
        return
    raise ValueError('accepted '+label)
def tape():
    with gzip.open(sorted(Path('evidence').glob('*.gz'))[0],'rt') as f:
        header=list(map(int,next(f).split()))
        stages=[]
        for i in range(3):
            h=list(map(int,next(f).split()))
            rows=[]
            for l in f:
                if l=='.\n':break
                rows.append(l)
            stages.append((h,rows))
    def test():
        s=''.join(' '.join(map(str,h))+'\n'+''.join(rows)+'.\n' for h,rows in stages)
        return Replay(header).run(StringIO(s),stages[-1][0][0]+stages[-1][0][1])
    test()
    h,r=stages[0]
    rec=r.pop(0)
    reject('missing terminal',test)
    r.insert(0,rec)
    h[8]-=10**8
    reject('invalid start',test)
    h[8]+=10**8
    h,r=stages[1]
    h[0]+=1
    reject('one fs gap',test)
    h[0]-=1
    h[14]+=10**8
    reject('charge too large for voltage box',test)
    h[14]-=2*10**8
    reject('impossible progress',test)
    h[14]+=10**8
    test()
def device():
    engine=Interval(Path(os.environ['BUILD']))
    row=[0,85,0,0,1,0,0,0,-25,25,0,0]
    engine(row,1000000)
    reject('false device ceiling',lambda:engine(row,-1000000))
if __name__=='__main__':
    tape()
    rows=[[j,970,1030,0,85] for j in range(2)]
    coverage(rows)
    reject('missing polarity',lambda:coverage(rows[:1]))
    rows[0][2]=1029
    reject('missing 1 mV',lambda:coverage(rows))
    if '--fresh' in sys.argv:device()
