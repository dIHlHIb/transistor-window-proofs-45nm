"""Check a two-sided numerical bracket with independent integrators and step halving."""
from search import *
def compare(z,goal,x,h):
    a=test(z,goal,x,h,'rk')
    b=test(z,goal,x,h,'trap')
    return [a,b]
def confirm(record,goal):
    z=record['input']
    a,b=record['local']
    lo,hi=round(a*1000)-8,round(b*1000)+8
    # Seek the nearest 0.001 ps-grid failure with a stable sign in both codes.
    @functools.lru_cache(None)
    def at(u):
        return [compare(z,goal,u*.001,h) for h in (.125,.0625,.03125)]
    while hi-lo>1:
        m=(hi+lo)//2
        if test(z,goal,.001*m,.0625)<=0:lo=m
        else:hi=m
    def fails(u):
        a=at(u)
        return max(a[1]+a[2])<0
    def passes(u):
        a=at(u)
        return min(a[1]+a[2])>0
    # Expand the simulation bracket if a very fast edge moves the
    # crossing during step refinement. Do not infer a sign by extrapolation.
    step=1
    while not fails(lo):
        hi=lo
        lo-=step
        step*=2
        need(step<=1024)
    step=1
    while fails(hi):
        lo=hi
        hi+=step
        step*=2
        need(step<=1024)
    while hi-lo>1:
        m=(hi+lo)//2
        if fails(m):lo=m
        else:hi=m
    step=1
    while not passes(hi):
        hi+=step
        step*=2
        need(step<=1024)
    low,high=at(lo),at(hi)
    need(jobs[goal][0]<=lo/1000<hi/1000<=jobs[goal][1])
    p=schedule(goal,lo*.001)
    q=schedule(goal,hi*.001)
    # Retest the proved input promise itself on the adverse physical settings.
    ok=compare(z,'setup',62,.125)
    need(min(ok)>0,ok)
    print(goal,'fs',lo,hi,'times',p,q,'mV',low,high,'proved timing',ok,flush=True)
    return dict(fail=p,pass_near=q,fail_margin=low,pass_margin=high,atClaim=ok)
if __name__=='__main__':
    record=json.loads((w/'search.json').read_text())
    output={}
    for goal in jobs:
        output[goal]=confirm(record[goal],goal)
        (w/'confirmed.json').write_text(json.dumps(output,indent=1)+'\n')
