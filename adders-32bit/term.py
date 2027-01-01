"""Generate a variant that can request drain+source conduction directly."""
from pathlib import Path
import os
b=Path(os.environ['BUILD'])
s=Path('finger.hpp').read_text()
def one(a,t):
    global s
    if s.count(a)!=1:raise ValueError(a)
    s=s.replace(a,t)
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
# All four current functionals in a single traversal.
one("std::array<N,3> q{},i{};", "std::array<N,3> q{}; std::array<N,4> i{};")
one("if(sum)id=0;","")
one("r.i[0]=(swapped?-id:id+impact)+diode","r.i[0]=diode")
one("r.i[2]=(swapped?id+impact:-id)+diode","r.i[2]=diode")
one("for(auto &x:r.i)x=x*1000;", """r.i[3]=r.i[0]+r.i[2]+impact;
        r.i[0]=r.i[0]+(swapped?-id:id+impact);
        r.i[2]=r.i[2]+(swapped?id+impact:-id);
        for(auto &x:r.i)x=x*1000;""")
(b/'pair.hpp').write_text(s)
