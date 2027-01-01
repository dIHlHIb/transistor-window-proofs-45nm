"""Untrusted slab generator."""
from bounds import Circuit, Lost, Slab, ceil

def sketch(c,t,u,k,x,speed):
    dt=u-t
    n=[a+1+ceil(f*dt,1000) for a,f in zip(k,speed)]
    g=[x[i]+max(0,ceil(dt*speed[i],1000*c.c[i]))+3 for i in c.sides]
    for r in range(14):
        b=Slab(c,t,u,g)
        req=list(g)
        for i in c.sides:
            peak=max(k[i]+1,n[i])
            if not b.wall(i,peak):
                req[i]=max(g[i]+2,ceil(peak+b.debit(i,g[i]),c.c[i])+2)
        if req!=g:
            g=req
            if max(g)>1370:break
            continue
        F=[]
        new=[]
        for i in c.faces:
            f=b.rate(i,k,n)
            if f is None:f=speed[i]
            F.append(f)
            new.append(k[i]+1+ceil(f*dt,1000))
        if all(j<=a for j,a in zip(new,n)):
            y=[b.upper(i,n[i]) for i in c.sides]
            return g,n,y,F
        n=[max(j+5000,a) if j>a else a for j,a in zip(new,n)]
    raise Lost('joint wall iteration '+str(g))

def band(z,rail,temp,call,dt):
    c=Circuit(z,rail,temp,call)
    k,x,t=c.launch(),c.start,0
    speed=[0 for _ in k]
    path=[]
    thresholds=c.thresholds()
    left=[0]*len(thresholds)
    right=[None]*len(thresholds)
    before=[True]*len(thresholds)
    while t<z['limit']*1000:
        h=min(dt,500) if t<max(r[2] for r in c.inputs.values())*1000 else dt
        while True:
            u=min(t+h,z['limit']*1000)
            try:
                g,n,y,F=sketch(c,t,u,k,x,speed)
                break
            except Lost as e:
                if h<=125: raise Lost(f'{t} fs {e}')
                h//=2
        path.append([u,g,n])
        for j,(i,(a,b)) in enumerate(thresholds):
            if g[i]>=a:before[j]=False
            if before[j]:left[j]=u
            if right[j] is None and -y[i^1]>b:right[j]=u
        if all(right):
            if not all(left): raise Lost("no positive pre-crossing interval")
            return [rail,path],list(zip(left,right))
        t,k,x,speed=u,n,y,F
    raise Lost('threshold not enclosed '+str(right))


def generate(z,h,call):
    l,r=z['rail']
    count=max(1,ceil(r-l,20))
    bands=[]
    limits=[]
    for i in range(count):
        V=[l+(r-l)*i//count,l+(r-l)*(i+1)//count]
        try:
            path,w=band(z,V,tuple(z['temp']),call,1000)
        except Lost as exc:raise Lost(f'{V} mV {exc}') from exc
        bands.append(path)
        limits.append(w)
    goals=[[k,u] for k,row in z['outputs'].items() for u in row[1:]]
    times=[[*goal,min(x[0] for x in windows),max(x[1] for x in windows)]
           for goal,windows in zip(goals,zip(*limits))]
    return dict(net=h,bands=bands,fs=times)
