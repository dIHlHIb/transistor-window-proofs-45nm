"""Independent reconstruction from the deck and integer walls only.
No time samples or cached device ceilings are certificate inputs."""
from net import need, integer, array

def vector(a,n,limit):
    for x in array(a,n): integer(x,-limit,limit)
    return a

def groups(z):
    # Number subsets by discovery in the undirected channel graph.
    nodes=list(z['nodes'])
    links=[(1<<nodes.index(d))|(1<<nodes.index(s))
           for _,d,g,s in z['mos'] if d in nodes and s in nodes]
    out=[1<<i for i in range(len(nodes))]
    j=0
    while j<len(out) and len(out)<=40:
        mask=out[j]
        if mask.bit_count()<4:
            for link in links:
                if mask&link and mask|link not in out: out.append(mask|link)
        j+=1
    return out

def verify_band(z,V,steps,call,stats):
    nodes=list(z['nodes'])
    C=[1000*a[-1] for a in z['nodes'].values()]
    sets=groups(z)
    sides=range(2*len(nodes))
    rows=range(2*len(sets))
    def stamp(index,w,a,b,charge):
        # Pin endpoints obtained directly in the device's own orientation.
        mask=sets[index//2]
        value=0
        for kind,*pins in z['mos']:
            p=int(kind=='p')
            active=[j for j,k in enumerate(pins) if k in nodes and mask>>nodes.index(k)&1]
            if not active:continue
            box=[]
            for j,k in enumerate(pins):
                if k in nodes:
                    i=nodes.index(k)
                    ref=z['nodes'][k][0]
                    r=2*i+p
                    l,h=-w[r^1],w[r]
                    if ref!=p:l,h=l+V[0],h+V[1]
                elif k in z['inputs'] and z['inputs'][k][2]:
                    begin,end,duration=z['inputs'][k]
                    T=duration*1000
                    f=lambda t: min(t,T) if begin==p else max(T-t,0)
                    l=min(f(a),f(b))*V[0]//T
                    h=(max(f(a),f(b))*V[1]+T-1)//T
                else:
                    bit=z['inputs'][k][0] if k in z['inputs'] else int(k=='V')
                    l,h=V if bit!=p else (0,0)
                if j==1:
                    l+=(-1)**p*z['shift'][p]
                    h+=(-1)**p*z['shift'][1-p]
                need(l<=h,'inverted terminal box')
                box.extend((l,h))
            if not charge and 0 in active and 2 in active:
                active=([1] if 1 in active else [])+[3]
            for j in active:
                value+=call(tuple(z['temp']),p,j,(-1)**(index%2+p),charge,tuple(box))
        return value

    x=[]
    for ref,low,high,_ in z['nodes'].values():
        x.extend((-low,high) if ref else (high,-low))
    qs=[C[i//2]*x[i]+stamp(i,x,0,0,True) for i in sides]
    old=[sum(qs[j] for j in sides if j%2==i%2 and (sets[i//2]>>(j//2))&1) for i in rows]
    time=0
    want=[(k,u) for k,output in z['outputs'].items() for u in output[1:]]
    early=[0]*len(want)
    late=[None]*len(want)
    need(type(steps) is list and 0<len(steps)<=20000,'empty or long path')
    for number,row in enumerate(steps):
        end,g,new=array(row,3)
        integer(end,time+1,z['limit']*1000)
        vector(g,len(sides),2000)
        vector(new,len(rows),10**10)
        stats['steps']+=1
        cache={}
        def loss(j,r):
            if (j,r) not in cache:
                window=g.copy()
                window[j^1]=min(window[j^1],-r)
                cache[j,r]=stamp(j^1,window,time,end,True)
            return cache[j,r]
        def project(j,cap):
            # Try two split positions. Validate the conclusion at the chosen one.
            r=g[j]
            for _ in range(2):
                q=-((-cap-loss(j,r))//C[j//2])
                if q>=r:break
                r=max(q,-g[j^1])
            w=max(r,-((-cap-loss(j,r))//C[j//2]))
            if w>=g[j]:return g[j]
            need(-g[j^1]<=r<=w and C[j//2]*w>=cap+loss(j,r),'projection')
            return w
        for j in sides:
            need(x[j]<=g[j] and g[j]+g[j^1]>0, f'voltage launch {number}/{j}')
            gap=C[j//2]*g[j]-loss(j,g[j])-max(old[j]+1,new[j])
            need(gap>0,f'wall {number}/{j}')
            stats['min_gap']=min(stats['min_gap'],gap)
        for i in rows:
            cut=g.copy()
            for m in [0]+sets:
                diff=m^sets[i//2]
                if diff.bit_count()!=1: continue
                if m:
                    v=2*sets.index(m)+i%2
                    lo,hi=old[v]+1,new[v]
                else:lo=hi=0
                j=2*(diff.bit_length()-1)+((i%2) if (m&diff) else (1-i%2))
                cap=max(lo-old[i],hi-new[i]+1)
                cut[j]=project(j,cap)
            need(all(cut[j]+cut[j^1]>=0 for j in sides),'empty projection')
            slope=stamp(i,cut,time,end,False)
            margin=(new[i]-old[i]-1)*1000-slope*(end-time)
            need(margin>=0,f'charge rate {number}/{i}')
            stats['rates']+=1
            stats['min_margin']=min(stats['min_margin'],margin)
        x=[project(j,new[j]) for j in sides]
        for i,(k,u) in enumerate(want):
            j=2*nodes.index(k)
            if z['nodes'][k][0]:
                before=V[0]-g[j+1]>u
                passed=V[1]+x[j]<u
            else:
                before=g[j]<u
                passed=-x[j+1]>u
            if early[i]==time and before: early[i]=end
            if late[i] is None and passed: late[i]=end
        time,old=end,new
    need(all(early) and all(late),'missing crossing or no positive floor')
    return [[k,u,l,h] for (k,u),l,h in zip(want,early,late)]

def verify(z,h,proof,call):
    need(type(proof) is dict and set(proof)=={'net','bands','fs'},'certificate fields')
    need(proof['net']==h,'netlist identity')
    bands=proof['bands']
    need(type(bands) is list and 1<=len(bands)<=16,'supply partition')
    prev=z['rail'][0]
    for band in bands:
        v,path=array(band,2)
        lo,hi=vector(v,2,1100)
        need(prev==lo and lo<=hi<=z['rail'][1] and (lo<hi or len(bands)==1),'supply cover')
        prev=hi
    need(prev==z['rail'][1],'incomplete cover')
    goals=[[k,u] for k,v in z['outputs'].items() for u in v[1:]]
    for goal,w in zip(goals,array(proof['fs'],len(goals))):
        k,u,l,r=array(w,4)
        need(type(u) is int and goal==[k,u],'wrong output or level')
        integer(l,1,z['limit']*1000)
        integer(r,l+1,z['limit']*1000)
    stats=dict(steps=0,rates=0,min_gap=10**20,min_margin=10**20)
    claims=[verify_band(z,v,path,call,stats) for v,path in bands]
    for i,(_,_,l,r) in enumerate(proof['fs']):
        need(l==min(b[i][2] for b in claims) and r==max(b[i][3] for b in claims),'window mismatch')
    return stats
