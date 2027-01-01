from replay import *
def export(p,path,deadline=90000):
    checks=list(p.checks)
    checks.extend(('out',p.bit,p.v,g[4]) for start,stop,_,g in p.trace if stop>deadline)
    def it(x):
        return '('+str(x)+')' if x<0 else str(x)
    def pair(rows):
        if len(rows)==1:return rows[0]
        i=len(rows)//2
        return '('+pair(rows[:i])+' && '+pair(rows[i:])+')'
    with open(path,'w') as f:
        print('import Exact\nopen Receipt\nset_option maxHeartbeats 1000000',file=f)
        for i in range(0,len(checks),64):
            terms=[' '.join([fn,*map(it,args)]) for fn,*args in checks[i:i+64]]
            print('theorem block'+str(i//64)+' : '+pair(terms)+' = true := by decide +kernel',file=f)
        print('#print axioms block0',file=f)
    print('exported',len(checks),path)
if __name__=='__main__':
    export(run(sys.argv[1]),Path(sys.argv[2]),int(sys.argv[3]))
