// Real formulas specialized from the flip-flop model (dIHlHIb, MIT).
// Forward, grounded normalized source and body. Restrict all selectors
// with open guards. No hull across jumps in the validated evaluator.
#pragma once
#include "ranges.hpp"
#include <input.hpp>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <iostream>
#include <iomanip>
#include <utility>
using std::array;
struct Failure {std::string reason;};
inline void check(bool test,const char* msg) {if(!test)throw Failure{msg};}
template<typename T> R val(const T& x){return val(x.a[0]);}
inline R val(double x){return R(x);}
inline R val(R x){return x;}
template<class T> void above(T x,double y,const char* msg){check(lo(val(x))>y,msg);}
template<class T> T decimal(double x){return T(wide(x,x));}
template<> inline double decimal(double x){return x;}
template<class T> T fourth(T x){return sqr(sqr(x));}

// In this file constants written c(...) use real decimal semantics.
// The other literals are exact binary numbers. p fields are binary64.
template<class T> struct Fet {
    const Params &p;
    static T c(double z){return decimal<T>(z);}
    const T eps=c(1.03594e-10), e=c(1.60219e-19), pi=c(3.14159265358979323846);
    const T ref=c(300.15), kb=c(8.617087e-5), v0=ref*kb;
    const T small=c(1.713908431e-15),big=c(5.834617425e14);
    const T W=c(2.5e-7)-2*T(p.wint),L=c(45e-9)+p.xl-2*T(p.lint);
    const T ox=p.epsrox*c(8.85418e-12), Cox=ox/p.toxe,Cp=ox/p.toxp;
    static T gap(T t){return c(1.16)-c(.000702)*sqr(t)/(t+1108);}
    T shortTerm(T x)const{
        above(34-x,0,"short effect");
        T a=Ex(-x);
        return a/(sqr(1-a)+2*small*a);
    }
    const T ni=c(1.45e10)*Ex(c(21.5565981)-gap(ref)/(2*v0));
    const T phi=v0*Ln(p.ndep/ni)+c(.4), ph=rt(phi), built=v0*Ln(T(p.nsd)*p.ndep/sqr(ni));
    const T xd=rt(2*eps*phi/(e*p.ndep*1000000));
    const T sc=L/rt(eps*xd/Cox),eta=p.eta0*shortTerm(p.dsub*sc);
    const T out=p.pdiblc2+p.pdiblc1*shortTerm(p.drout*sc);
    const T fermi=phi+p.vfb, vth=p.vth0<0?-p.vth0:p.vth0, m=.5+arc(T(p.minv))/pi;
    const T dw=p.vth0<0?T(0):4*(vth-fermi), fringe=2*ox*L1(c(.4e-6)/p.toxe)/pi;
    const T len=rt(3*T(p.xj)*p.toxe),Cfac=1+powr(c(1e-7)/L,c(.6));
    const T K=p.k1,edge=v0*Ln(T(p.ngate)/p.nsd);
    const T lD=rt(eps*v0/(e*p.ndep*1000000))/3;
    const T ac=p.acde*powr(p.ndep/c(2e16),T(-.25))/(100000000*T(p.toxp));
    const T pre=c(p.vth0<0?3.42537e-7:4.97232e-7)*W/sqr(T(p.toxe));
    const T ba=-c(p.vth0<0?1.16645e12:7.45669e11)*p.toxe;
    const T n=1+p.nfactor*eps/(Cox*xd),rl=L/(L+2*rt(p.xj*xd)), bcoef=K/(2*ph)+p.k2;
    const T A0=1+bcoef*rl, Acv=A0*Cfac;
    T v,fb,mob,ua,ub,vel,rds,z,js,pb,psw,bot,side;
    Fet(int pol,T temp):p(model[pol]){
        // Sign and domain prerequisites of the general terminal law.
        check((pol ? p.vth0<0 : p.vth0>0) && p.delta>0 && p.toxe>0 &&
              p.toxp>0 && p.ngate>0 && p.bgidl>0 && p.k1>0 &&
              p.cgdo>=0 && p.cgdl>=0 && p.ckappad>0 &&
              p.mjswd>0 && p.mjswd<1 && p.cjd>=0 && p.cjs>=0 &&
              p.cjswd>=0 && p.cjsws>=0 && p.cjswgd>=0 && p.cjswgs>=0 &&
              p.jsd>=0 && p.jswd>=0 && p.jswgd>=0 &&
              p.nigbacc>0 && p.nigbinv>0, "field signs");
        T dt=temp-27,t=temp+c(273.15),ratio=t/ref,h=dt/ref;
        above(W,0,"width");above(L,0,"length");above(Cox,0,"oxide");
        above(t,0,"kelvin");above(1+p.tcj*dt,0,"bottom scale");
        above(1+p.tcjsw*dt,0,"wall scale");
        v=kb*t;
        fb=vth-phi-K*ph-(built-phi)*shortTerm(sc*p.dvt1)+(p.kt1+p.kt1l/L)*h;
        mob=p.u0*powr(ratio,T(p.ute));
        ua=p.ua+p.ua1*h;ub=p.ub+p.ub1*h;
        vel=p.vsat-p.at*h;rds=2*(p.rdsw+p.prt*h)*(1+rt(c(1.01)));
        z=W*vel*Cox*rds;
        T scale=Ex(gap(ref)/v0-gap(t)/v+p.xtid*Ln(ratio));
        js=scale*(c(2.5e-14)*p.jsd+c(.3e-6)*p.jswd+c(2.5e-7)*p.jswgd);
        pb=1-p.tpb*dt;psw=1-p.tpbsw*dt;
        bot=c(2.5e-14)*p.cjd*(1+p.tcj*dt);
        side=(c(.3e-6)*p.cjswd+c(2.5e-7)*p.cjswgd)*(1+p.tcjsw*dt);
        above(pol?fermi-vth:vth-fermi,0,"centroid branch");
        above(-fb,0,"flat");above(pb,0,"pb");above(psw,0,"psw");
        above(vel,0,"vel");above(z,0,"z");above(Acv,1,"Acv");above(A0,.125,"A0");
        above(rds,0,"resistance");above(n,0,"slope factor");
    }
    T clip(T x)const{
        if(hi(val(x)) < -34)return small;
        if(lo(val(x)) > 34)return big;
        above(x,-34,"exp low cut");above(34-x,0,"exp high cut");return Ex(x);
    }
    T centro(T x)const{
        T thick=c(1.9e-9)/(1+powr((x+dw)/(T(200000000)*p.toxp),c(.7)));
        return Cp/(1+thick*Cp/eps);
    }
    T overlap(T u)const{
        T a=u+c(.02),b=(a-rt(sqr(a)+c(.08)))/2;
        return W*((p.cgdo+fringe)*u+p.cgdl*(u-b-p.ckappad*(rt(1-4*b/p.ckappad)-1)/2));
    }
    array<T,4> operator()(T D,T G)const{
        above(D,0,"exchange");above(fermi-G,0,"poly");above(p.egidl+G-D,0,"GIDL");
        T s=n*v,th=fb+phi+K*ph-eta*D+s*L1(p.dvtp0/L*(1+Ex(-p.dvtp1*D)));
        T ov=G-th;
        auto drive=[&](T f,T off){
            return s*L1(Ex(f*ov/s))/(f+n*Cox*xd/eps*Ex((off-(1-f)*ov)/s));
        };
        T norm=G-fb,a0=-norm-c(.02),acc=(a0+rt(sqr(a0)-c(.08)*fb))/2;
        T surface=norm+acc;
        T ucv=drive(.5,p.voffcv);
        T a=ucv-v*L1(ucv*(2*K*ph+ucv)/(p.moin*v*sqr(K)))-c(.001);
        T rod=rt(sqr(a)+c(.004)*ucv);
        T inv=hi(val(a))<0?c(.002)*ucv/(rod-a):(a+rod)/2;
        T vs=inv/Acv;
        above(ucv,0,"ucv");above(surface-ucv,0,"cv surface");above(inv,0,"inv");
        T y=1-2*D/(D+vs+c(.02)+rt(sqr(D-vs+c(.02))+c(.08)*vs));
        T area=W*L*centro(ucv)*inv;
        T part=(4+y*(8+y*(12+y*6)))/(15*sqr(1+y));
        T jcap=2*bot*pb*(rt(1+D/pb)-1)
              +side*psw*(powr(1+D/psw,1-T(p.mjswd))-1)/(1-T(p.mjswd));
        T ovd=overlap(G-D);
        T qd=jcap-ovd-area*part;
        T link=c(.001)*p.toxp,j=lD*(1-Ex(ac*norm))-link;
        T width=lD-(j+rt(sqr(j)+4*link*lD))/2;
        T C=W*L*Cp/(1+Cp*width/eps);
        T sub=K*(rt(sqr(K)/4+surface-ucv)-K/2);
        T unit=2*(1+y+y*y)/(3*(1+y));
        T qg=C*(sub-acc)+area*(1-(1-unit)/Acv)+ovd+overlap(G)+p.cgbo*L*G;

        T u=drive(m,p.voff),field=(u+2*th)/p.toxe;
        T A=A0-bcoef*p.ags*u*rl*rl*rl;
        T mu=mob/(1+field*(ua+ub*field));
        T E=2*vel*L/mu,w=u+2*v;
        above(A,.125,"A");above(E,0,"E");above(surface-u,0,"iv surface");above(u,0,"u");
        T Y=A*E/w,J=A*z;
        T f=2*(Y+2*J)/(1+Y+3*J+rt(sqr(1+Y)+J*(6+2*Y+J)));
        T sat=f*w/A,delta=p.delta;
        T root=rt(sqr(sat-D-delta)+4*delta*sat);
        T d=2*D*sat/(D+sat+delta+root);
        T extra=D-d;
        T Eav=(E+sat+2*z*u*(1-f/2))/(1+A*z);
        T ch=mu*centro(u)*(W/L)*u*(1-d*A/(2*w))/(1+d/E);
        T conduct=ch/(1+ch*rds);
        T pk=w/(w+p.fprout*rt(L)),pv=1+p.pvag*u/E;
        T cl=pk*pv*(1+rds*conduct)*L*(1+sat/E)/(p.pclm*len);
        above(cl,0,"cl");above(Eav,0,"Eav");above(extra-c(1e-10),0,"CLM");
        T increase=L1(cl*extra/Eav)/cl;
        T dibl=w*pv/((1+f)*out);
        T dits=pk*(1+(1+p.pditsl*L)*Ex(p.pditsd*D))/p.pdits;
        T main=d*conduct*(1+increase)*(1+extra/dibl)*(1+extra/dits);
        above(p.pscbe1*len/34-extra,0,"SCBE");above(T(p.beta0)/34-extra,0,"impact");
        T id=main*(1+extra*p.pscbe2/L/big);
        T impact=main*extra*(p.alpha0/L+p.alpha1)*small;
        T tox=u+K*(rt(sqr(K)/4+surface-u)-K/2);
        auto barrier=[&](T x,T pref,T a,T b,T k){return clip(pref*(a-b*x)*(1+k*x));};
        T ig=pre*L*G*v*L1(clip((G-vth)/v))*barrier(tox,ba,p.aigc,p.bigc,p.cigc);
        auto edgeI=[&](T x){
            T t=rt(sqr(x-edge)+c(.0001));
            return pre*p.lint*x*t*barrier(t,ba,p.aigsd,p.bigsd,p.cigsd);
        };
        T ed=Ex(-d),den=sqr(d)+c(.0002);
        T fd=(1-ed*(1+d)+c(.0001))/den,fs=(d-1+ed+c(.0001))/den;
        T leak=edgeI(G-D);
        T drain=id+impact+js*(1-clip(-D/v))-leak-ig*fd;
        auto soft=[&](T x,T b){
            T u=x/(v*b);
            return lo(val(u))>34?x:v*b*L1(clip(u));
        };
        T bg=-c(7.45669e11)*p.toxe;
        T gb=c(4.97232e-7)*W*L*G/sqr(T(p.toxe))*(
            soft(-norm,p.nigbacc)*barrier(acc,bg,p.aigbacc,p.bigbacc,p.cigbacc)
            +c(.75610)*soft(tox-p.eigbinv,p.nigbinv)
             *barrier(tox,bg*c(1.31724),p.aigbinv,p.bigbinv,p.cigbinv));
        T gate=gb+leak+edgeI(G)+ig*(fd+fs);
        return {qd*1e15,qg*1e15,drain*1000,gate*1000};
    }
};
