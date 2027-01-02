"""Small exact last step. Input is the rigorous event data in binary64 hex."""
from fractions import Fraction as Q
from pathlib import Path
from dataclasses import dataclass
import sys

def require(ok, what):
    if not ok:
        raise ValueError(what)

def read(s):
    return Q.from_float(float.fromhex(s))

@dataclass(frozen=True)
class I:
    a: Q
    b: Q
    def __post_init__(self):
        require(self.a <= self.b, 'unordered')
    def __neg__(self):
        return I(-self.b,-self.a)
    def __add__(self, x):
        x=iv(x)
        return I(self.a+x.a,self.b+x.b)
    __radd__=__add__
    def __sub__(self, x):
        return self+(-x)
    def __rsub__(self, x):
        return -self+x
    def __mul__(self, x):
        x=iv(x)
        t=[a*b for a in (self.a,self.b) for b in (x.a,x.b)]
        return I(min(t),max(t))
    __rmul__=__mul__
    def __truediv__(self, x):
        x=iv(x)
        require(x.a*x.b>0,'division by zero')
        return self*I(Q(1)/x.b,Q(1)/x.a)
    def mag(self):
        return max(-self.a,self.b)
    def bounds(self,scale):
        return self.a*scale//1,-(-self.b*scale//1)
    def string(self,digits=9):
        scale=10**digits
        def fmt(x):
            a,b=divmod(abs(int(x)),scale)
            return ('-' if x<0 else '')+str(a)+'.'+str(b).zfill(digits)
        return '['+', '.join(map(fmt,self.bounds(scale)))+']'

def sym(x):
    return I(-x,x)
def iv(x):
    return x if isinstance(x,I) else I(x,x)
def invsolve(a,b,c,d,u,v):
    det=(1-a)*(1-d)-b*c
    return ((1-d)*u+b*v)/det,(c*u+(1-a)*v)/det

def datafile(file):
    data=[list(map(read,line.split())) for line in Path(file).read_text().splitlines()]
    require([len(t) for t in data]==[10]*4,'event data')
    return data[0],[[I(*row[i:i+2]) for i in range(0,10,2)] for row in data[1:]]

def certify(file, verbose=True, sign=0):
    head,(tau,f,g)=datafile(file)
    V,T,S,y,z,H,r,s,dv,dt=head
    require(min(r,s,dv,dt,H)>0,'box')
    a,b=f[1:3]
    c,d=g[1:3]
    k1=a.mag()+b.mag()*s/r
    k2=c.mag()*r/s+d.mag()
    m1=f[0].mag()+f[3].mag()*dv+f[4].mag()*dt
    m2=g[0].mag()+g[3].mag()*dv+g[4].mag()*dt
    require(k1*r+m1<r and k2*s+m2<s,'strict contraction or self-map')
    def period(x,y):
        return 3*(x+tau[1]*y[0]+tau[2]*y[1])
    # Family derivative via implicit differentiation at the fixed point.
    deriv=[period(tau[i],invsolve(a,b,c,d,f[i],g[i])) for i in (3,4)]
    center=3*H+period(tau[0],invsolve(a,b,c,d,f[0],g[0]))
    whole=center+deriv[0]*sym(dv)+deriv[1]*sym(dt)
    targetV=Q('.17')+sign*Q('.000008')
    targetT=sign*Q('.004')
    nominal=center+deriv[0]*(targetV-V)+deriv[1]*(targetT-T)
    require(dv>=abs(targetV-V)+(0 if sign else Q('.000008')) and
            dt>=abs(targetT-T)+(0 if sign else Q('.004')),'parameter coverage')
    require(max(x.b for x in deriv)<0,'derivative signs')
    require(whole.a>0 and 1000*(whole.b-whole.a)<whole.a,'period width')
    if verbose:
        print('radii',float(r),float(s),'section',float(S),float(y),float(z))
        for label,t in zip(['norm1','norm2','image1','image2'],[k1,k2,k1+m1/r,k2+m2/s]):
            print(label,iv(t).string())
        for label,t in zip(['nominal ps','whole ps','ps/V','ps/degree C'],[nominal,whole]+deriv):
            print(label,t.string())
        for label,t in [('nominal',nominal),('whole',whole)]:
            print(label,'width ppm',iv(10**6*(t.b-t.a)/t.a).string())
    return nominal,whole,deriv,(k1,k2,m1/r,m2/s)

def allcases(folder,verbose=True):
    folder=Path(folder)
    path=folder/'family.hex'
    if verbose: print('family')
    point,wide,deriv,_=certify(path,verbose)
    main=datafile(path)[0]
    extrema=[]
    for case,sign in [('fast',1),('slow',-1)]:
        path=folder/(case+'.hex')
        if verbose: print(case)
        corner=certify(path,verbose,sign)[0]
        more=datafile(path)[0]
        require(more[2]==main[2] and all(abs(more[j]-main[j])+more[j+3]<main[j+3]
                for j in (3,4)),'corner section containment')
        extrema.append(corner)
    fast,slow=extrema
    sharp=I(fast.a,slow.b)
    require(wide.a<=fast.a<=fast.b<point.a<=point.b<slow.a<=slow.b<=wide.b,'nesting')
    if verbose:
        print('sharp ps',sharp.string())
        print('width ppm',iv(10**6*(sharp.b-sharp.a)/sharp.a).string())
    return point,sharp,fast,slow,deriv

if __name__=='__main__':
    allcases(sys.argv[1] if len(sys.argv)>1 else 'results')
