"""Near the failure vary the earlier history and approach a step on release.
This gives admissible mathematical stimuli. Such edges need not be practical."""
from confirm import *
def closer(src):
    record=json.loads((src/'search.json').read_text())
    old=[record[k]['input'] for k in ('hold','pair')]
    out={}
    for goal in ('hold','pair'):
        pool=[]
        for b,v,s in old:
            for a in (.001,.0625,2.,8.):
                for e in (.001,.01,.0625):
                    pool.append([b,v,[a,e]])
        x=record[goal]['local'][0]+.028
        # Score candidates close to their own transitions to avoid
        # ordering widely saturated failures by rail noise.
        starts=[]
        for z in pool:
            l,h=x-1,x+1
            if test(z,goal,l,.5)>0:continue
            if test(z,goal,h,.5)<=0:continue
            for _ in range(10):
                m=(l+h)/2
                if test(z,goal,m,.5)<=0:l=m
                else:h=m
            starts.append([l,h,z])
        lead=max(starts,key=lambda q:q[0])[0]
        choices=[z for l,h,z in starts if l>=lead-.004]
        z=min(choices,key=lambda t:test(t,goal,lead,.125))
        s=bracket(z,goal,.25,.000125)
        proof=confirm(dict(input=z,local=s),goal)
        j=1 if goal=='hold' else 0
        change=0 if j else 62
        l=proof['fail'][j]-change
        h=proof['pass_near'][j]-change
        extra=[[q,compare(z,goal,l,q),compare(z,goal,h,q)] for q in (.015625,.0078125)]
        later=[[t,compare(z,goal,t,.125)] for t in (h+.05,(h+0)/2,0.)]
        out[goal]=dict(input=z,physical=physical(z[1]),brackets=starts,
                       confirmed=proof,extra=extra,later=later)
        print('release',goal,z[2],l,h,extra,flush=True)
        (w/'closer.json').write_text(json.dumps(out,indent=1)+'\n')
if __name__=='__main__':closer(Path(sys.argv[1]) if len(sys.argv)>1 else w)
