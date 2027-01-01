"""Single edge, both polarities. Continuous ranges are searched, never certified here."""
from sim import *
import random, time
seed=451231
rng=random.Random(seed)
jobs={'setup':(0,47),'hold':(-35,4),'cq':(18,90),'pair':(-30,1)}
def schedule(goal,x):
    # x increases with the strength of the timing requirement on the environment.
    # In the last case the maximum reduction of the two coordinates is -x.
    return dict(setup=(x,6,90),hold=(62,x,90),cq=(62,6,x),pair=(62+x,6+x,90))[goal]
def base(bit,idx):return (bit,corner(bit,idx),[.125,.125])
calls=0
def test(z,goal,val,h=1.,mode='rk'):
    global calls
    calls+=1
    b,v,s=z
    p=schedule(goal,val)
    return assess(b,v,*p,h,mode,s)[0]
def bracket(z,goal,h=1.,resolution=.015625):
    l,r=jobs[goal]
    need(test(z,goal,l,h)<=0<test(z,goal,r,h),z,goal,l,r)
    while r-l>resolution:
        m=(l+r)/2
        if test(z,goal,m,h)<=0:l=m
        else:r=m
    return l,r
def corners(goal):
    rows=[]
    for b in (0,1):
        for i in range(8):
            p=base(b,i)
            a,c=bracket(p,goal,resolution=.0625)
            rows.append([a,c,b,i])
    return rows
def candidates(goal):
    for b in (0,1):
        for i in range(8):
            yield base(b,i)
        for i in range(48):
            vals=[rng.random() if i%3==0 else rng.randint(0,1) for _ in range(36)]
            if i%3==2:
                vals[0:2]=[1,0] if goal in ('hold','pair') else [0,1]
                vals[2:8]=corner(b,0)[2:8]
            yield b,vals,[rng.choice([.0625,.125,.5,2.,6.,12.]) for _ in range(2)]
def descent(z,goal,x):
    b,v,s=z
    for j in range(2):
        indices=list(range(38))
        if j:rng.shuffle(indices)
        for i in indices:
            if i<36:
                alt=[(b,v[:i]+[q]+v[i+1:],s) for q in (0.,1.) if q!=v[i]]
            else:
                a=i-36
                alt=[(b,v,s[:a]+[q]+s[a+1:]) for q in (.0625,.125,1.,4.,8.,12.) if s[a]!=q]
            values=[(b,v,s),*alt]
            b,v,s=min(values,key=lambda w:test(w,goal,x))
        x,_=bracket((b,v,s),goal,resolution=.015625)
    return b,v,s
def run(goal):
    rows=corners(goal)
    pool=list(candidates(goal))
    finalists=[]
    for bit in (0,1):
        x=max(row[0] for row in rows if row[2]==bit)
        winner=min((z for z in pool if z[0]==bit),key=lambda z:test(z,goal,x))
        z=descent(winner,goal,x)
        a,b=bracket(z,goal,.5,resolution=.002)
        finalists.append([a,b,z])
    a,b,z=max(finalists,key=lambda row:row[0])
    # Extra probes in the region nominally passing the local bracket.
    high=dict(setup=62,hold=6,cq=90,pair=0)[goal]
    probes=[[t,test(z,goal,t,.5)] for t in [b+(high-b)*j/10 for j in range(1,11)]]
    # Try perturbations near the adverse waveform and timing boundary.
    probe_input=z
    near=[]
    for _ in range(40):
        bit,v,s=z
        u=v.copy()
        for j in rng.sample(range(len(u)),rng.randint(1,5)):u[j]=rng.random()
        near.append((bit,u,s))
    z=min([z,*near],key=lambda p:test(p,goal,a,.5))
    c,d=bracket(z,goal,.25,.000125)
    return dict(corners=rows,finalists=finalists,probes=probes,probe_input=probe_input,before=[a,b],
                local=[c,d],input=z,physical=physical(z[1]),times=schedule(goal,c),cumulative=calls)
