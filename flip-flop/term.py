"""Generate a variant that can request drain+source conduction directly."""
from pathlib import Path
import os
b=Path(os.environ['BUILD'])
s=Path('device/finger.hpp').read_text()
def one(a,t):
    global s
    if s.count(a)!=1:raise ValueError(a)
    s=s.replace(a,t)
s=s.replace("c(5e-7)", "c(2.5e-7)").replace("c(5.5e-14)", "c(2.75e-14)").replace("c(5e-14)","c(2.5e-14)").replace("rds=(p.rdsw","rds=2*(p.rdsw")
one('bool swapped)const','bool swapped,bool sum=false)const')
one('N impact=main','if(sum)id=0; // cancels in the requested sum\n        N impact=main')
(b/'pair.hpp').write_text(s)
# Tighten variable-temperature and saturation dependencies.
one('return s*L1(Ex(f*ov/s))/(f+', '''N soft=inc([&](N t,N x){return t*L1(Ex(f*x/t));},s,ov);
            return soft/(f+''')
one('N sat=f*w/A,delta=p.delta;', '''N sat=inc([](N w,N E,N z,N neg){
            N A=-neg,y=A*E/w,j=A*z,b=1+y+3*j;
            return (w/A)*(2*(y+2*j)/(b+rt(sqr(1+y)+j*(6+2*y+j))));
        },w,E,z,-A),delta=p.delta;''')
one('N main=d*conduct*(1+increase)', '''N tr=d*conduct;
        if constexpr(std::is_same_v<N,R>){
            N k=(W/L)*inc([&](N x){return centro(x)*x;},u);
            N h=1/mu,j=1/(2*vel*L),b=A/(2*w);
            N o=(lo(d)+hi(d))*.5;
            N l0=k*(1-b*o);
            N g0=o*l0/(h+j*o+rds*l0);
            N diff=k*(1-b*(d+o))-g0*(j-rds*k*b);
            N q=h+j*d+rds*k*cut(1-b*d,.5,1);
            N centered=g0+(d-o)*diff/q;
            tr=cut(tr,lo(centered),hi(centered));
        }
        N main=tr*(1+increase)''')
(b/'pair.hpp').write_text(s)
# For proofs only evaluate a requested part of the equation.
one('bool sum=false)const','bool sum=false,int port=-1,bool charge=false)const')
one('        {\n            N u=drive(.5', '        if(port<0||charge){\n            N u=drive(.5')
one('            r.q[0]=','            if(port<0||port==0)r.q[0]=')
one('            r.q[2]=','            if(port<0||port==2)r.q[2]=')
one('            {\n                N link=', '            if(port<0||port==1){\n                N link=')
one('for(auto &q:r.q)q=q*1e15;', 'for(auto &q:r.q)q=q*1e15; if(charge)return r;')
one('        r.i[0]=', '        if(port!=1&&port!=2)r.i[0]=')
one('        r.i[2]=', '        if(port!=1&&port!=0)r.i[2]=')
one('        {\n            auto soften=', '        if(port<0||port==1){\n            auto soften=')
(b/'bounds.hpp').write_text(s)
