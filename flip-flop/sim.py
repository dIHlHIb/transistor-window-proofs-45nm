"""Two finite tests. Units are V, fF, ps. z in [0,1]^36."""
from proof import *
import math,functools
w=Path(os.environ['BUILD'])
D=c.c_double
I=c.c_int
card=os.fsencode(w/'equivalent.pm')
pins=[]
for typ,a,b,s,m in cell['groups_DGS']:
    pins+=m*[int(typ=='p'),*[nodes.index(i) if i in nodes else -1-'0VDCN'.index(i) for i in (a,b,s)]]
need(len(pins)==88)
pins=(I*88)(*pins)
@functools.lru_cache(None)
def fn(mode):
    f=c.CDLL(str(w/(mode+'.so'))).run
    f.argtypes=[c.c_char_p,c.POINTER(I),c.POINTER(D),I,c.POINTER(D),c.POINTER(D)]
    return f
def physical(z):
    need(len(z)==36 and all(0<=i<=1 for i in z))
    v=(970+z[0]*60)*.001
    return [v,85*z[1],*[a*v for a in z[2:8]],*[(a+x*(b-a))*.001 for (a,b),x in zip(cap,z[8:14])],
        *[.025*(2*x-1) for x in z[14:]]]
def corner(bit,i):
    return [i//4,(i//2)%2]+[int(x in 'XKQ')^bit for x in nodes]+[i%2]*6+[.5]*22
def sim(bit,z,S,H,L,h=.5,mode='rk',slews=(1.,1.),until=100,extra=()):
    p=physical(z);v=p[0]
    a,b=slews
    need(-100<=-S-a<-S<=H<H+b and L<=until<=100)
    def wave(t):
        c=max(0,min(1,(t+6)/12,(106-t)/12))
        d=max(0,min(1,(t+S+a)/a,(H+b-t)/b))
        return t,v*(d if bit else 1-d),v*c
    knots=sorted(t for t in {-100,-S-a,-S,H,H+b,-6,6,94,L,until,*extra} if -100<=t<=until)
    dr=[*wave(-100)]
    for x,y in zip(knots,knots[1:]):
        n=max(1,math.ceil((y-x)/h-1e-10))
        if (-S-a<=x and y<=-S) or (H<=x and y<=H+b):
            n=max(n,16,math.ceil(2/h))
        for j in range(1,n+1):dr.extend(wave(y if j==n else x+(y-x)*j/n))
    n=len(dr)//3
    out=(D*(6*n))()
    status=fn(mode)(card,pins,(D*36)(*p),n-1,(D*len(dr))(*dr),out)
    if status:raise ArithmeticError((mode,status))
    return dr[::3],out
def assess(bit,z,S,H,L,*args,**kw):
    ts,y=sim(bit,z,S,H,L,*args,**kw)
    margins=[x*1000-800 if bit else 200-x*1000 for x in y[4::6]]
    k=ts.index(L)
    return min(margins[k:]),margins[k],max((t for t,d in zip(ts,margins) if d<=0),default=-101.)
