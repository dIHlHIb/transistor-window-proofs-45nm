// Independent evaluation of the comparison equations specified by the
// dIHlHIb read-cycle law. input.hpp comes only from the reader's own file.
#pragma once
#include "ranges.hpp"
#include <input.hpp>
template<class N> struct Pins {std::array<N,3> q{},i{};};
template<class N> struct Finger {
    const Params &p;
    bool pm;
    static N c(double z){return deci<N>(z);}
    const N eps=c(1.03594e-10), electron=c(1.60219e-19), pi=c(3.14159265358979323846);
    const N ref=c(300.15), kb=c(8.617087e-5), v0=ref*kb;
    const N small=c(1.713908431e-15),big=c(5.834617425e14);
    const N W=c(1e-6)-2*N(p.wint),L=c(45e-9)+p.xl-2*N(p.lint);
    const N ox=p.epsrox*c(8.85418e-12), Cox=ox/p.toxe,Cp=ox/p.toxp;
    const N ni=c(1.45e10)*Ex(c(21.5565981)-gap(ref)/(2*v0));
    const N phi=v0*Ln(p.ndep/ni)+c(.4), ph=rt(phi), built=v0*Ln(N(p.nsd)*p.ndep/sqr(ni));
    const N l0=rt(2*eps*phi/(electron*p.ndep*1000000));
    const N sc=L/rt(eps*l0/Cox),eta=p.eta0*shortTerm(p.dsub*sc);
    const N out=p.pdiblc2+p.pdiblc1*shortTerm(p.drout*sc);
    const N fermi=phi+p.vfb,poly=electron*p.ngate*1000000*eps/sqr(Cox);
    const N vth=pm?-p.vth0:p.vth0, m=.5+arc(N(p.minv))/pi;
    const N dw=pos(4*(vth-fermi)),fringe=2*ox*L1(c(.4e-6)/p.toxe)/pi;
    const N len=rt(3*N(p.xj)*p.toxe),Cfac=1+powr(c(1e-7)/L,c(.6));
    const N K=p.k1,K2=p.k2,edge=v0*Ln(N(p.ngate)/p.nsd);
    const N lD=rt(eps*v0/(electron*p.ndep*1000000))/3;
    const N ac=p.acde*powr(p.ndep/c(2e16),N(-.25))/(100000000*N(p.toxp));
    const N pre=c(pm?3.42537e-7:4.97232e-7)*W/sqr(N(p.toxe));
    const N ba=-c(pm?1.16645e12:7.45669e11)*p.toxe;
    N dt,T,v,ratio,h,dV,fb,mob,ua,ub,uc,vel,rds,z,scaleJ,pb,psw,bot,side;
    static N gap(N t){return c(1.16)-c(.000702)*sqr(t)/(t+1108);}
    N shortTerm(N t)const{
        if(hi(t)>=34)throw Split{};
        N y=Ex(t);
        return y/(sqr(y-1)+2*small*y);
    }
    Finger(int pol,N temp):p(model[pol]),pm(pol){
        dt=temp-27; T=temp+c(273.15);v=kb*T;ratio=T/ref;h=dt/ref;
        dV=(p.kt1+p.kt1l/L)*h;
        fb=vth-phi-K*ph-(built-phi)*shortTerm(sc*p.dvt1)+dV;
        mob=p.u0*powr(ratio,N(p.ute));
        ua=p.ua+p.ua1*h;ub=p.ub+p.ub1*h;uc=p.uc1*h;
        vel=p.vsat-p.at*h;rds=(p.rdsw+p.prt*h)*(1+rt(c(1.01)))/2;
        z=W*vel*Cox*rds;
        scaleJ=Ex(gap(ref)/v0-gap(T)/v+p.xtid*Ln(ratio));
        pb=1-p.tpb*dt;psw=1-p.tpbsw*dt;
        bot=1+p.tcj*dt;side=1+p.tcjsw*dt;
        if(!(hi(fb)<0 && lo(pb)>0 && lo(psw)>0 && lo(z)>0 && lo(vel)>0 &&
             lo(rds)>0 && lo(poly)>0 && lo(bot)>0 && lo(side)>0 &&
             lo(pm?fermi-vth:vth-fermi)>0 && p.cgdo>=0 && p.cgdl>=0 &&
             p.ckappad>0 && p.mjswd>0 && p.mjswd<1 && p.cgidl>0 &&
             p.mjs>0 && p.mjs<1 && p.mjd>0 && p.mjd<1 && p.delta>0 &&
             p.cjd>=0 && p.cjs>=0 && p.cjswd>=0 && p.cjsws>=0 &&
             p.cjswgd>=0 && p.cjswgs>=0))throw Split{};
    }
    N clip(N a)const{
        if(hi(a)<-34)return small;
        if(lo(a)>34)return big;
        N e=Ex(cut(a,-34,34));
        if(lo(a)<=-34)e=join(e,small);
        if(hi(a)>=34)e=join(e,big);
        return e;
    }
    N polyGate(N raw)const{
        return inc([&](N x){
            N y=pos(x-fermi);
            N b=c(1.07)-sqr(2*y/(1+rt(1+2*y/poly)))/(2*poly);
            return x-c(1.12)+(b+rt(sqr(b)+c(.224)))/2;
        },raw);
    }
    N centro(N x)const{
        N thick=c(1.9e-9)/(1+powr((x+dw)/(N(200000000)*p.toxp),c(.7)));
        return Cp/(1+thick*Cp/eps);
    }
    N overlap(N x)const{
        return inc([&](N u){
            N a=u+c(.02),b=(a-rt(sqr(a)+c(.08)))/2;
            return W*((p.cgdo+fringe)*u+p.cgdl*(u-b-p.ckappad*(rt(1-4*b/p.ckappad)-1)/2));
        },x);
    }
    N junction(N bias,bool src)const{
        N Cb=(src?c(1.1e-13)*p.cjs:c(1e-13)*p.cjd)*bot;
        N Cs=(src?c(.2e-6)*p.cjsws+c(1e-6)*p.cjswgs:c(.3e-6)*p.cjswd+c(1e-6)*p.cjswgd)*side;
        return inc([&](N u){
            auto component=[&](N cap,N pot,N grade){
                return cap*inc([&](N P){
                    if(lo(u)<=0)return u*(1-grade*u/(2*P));
                    return P*(powr(1+u/P,1-grade)-1)/(1-grade);
                },pot);
            };
            return component(Cb,pb,src?p.mjs:p.mjd)+component(Cs,psw,p.mjswd);
        },bias);
    }
    // Evaluate the entire D,G,S tuple in one closed exchange half.
    Pins<N> eval(N D,N G,N S,bool swapped)const{
        Pins<N> r;
        N low=swapped?D:S,V=pos(swapped?S-D:D-S),g=polyGate(G-low);
        N body=inc([&](N x){
            N a=x+30-c(.001),b=(a+rt(sqr(a)+c(.12)))/2-30;
            N k=c(.95)*phi, t=k-b-c(.001);
            return k-(t+rt(sqr(t)+c(.004)*k))/2;
        },-low);
        N psi=rt(phi-body),xd=l0*psi/ph,n=1+p.nfactor*eps/(Cox*xd),s=n*v;
        N shift=shortTerm(p.dvt1*L/(rt(eps*xd/Cox)*(1+p.dvt2*body)));
        N th=vth+K*(psi-ph)-K2*body-(built-phi)*shift-eta*V+dV+p.kt2*h*body
              +s*L1(p.dvtp0/L*(1+Ex(-p.dvtp1*V)));
        N ov=g-th;
        auto drive=[&](N f,N off){
            return s*L1(Ex(f*ov/s))/(f+n*Cox*l0/eps*Ex((off-(1-f)*ov)/s));
        };
        N Rl=L/(L+2*rt(p.xj*xd)),bcoef=K/(2*psi)+K2;
        N den=1+p.keta*body,A0=1+bcoef*Rl;
        N norm=g-body-fb;
        N acc=inc([&](N x){N a=x-c(.02);return (a+rt(sqr(a)-c(.08)*fb))/2;},-norm);
        N surface=inc([&](N x){
            return (x-c(.02)+rt(sqr(x+c(.02))-c(.08)*fb))/2;
        },norm);
        N gd=G-D,gs=G-S;
        if(lo(1+p.dvt2*body)<=.5 || lo(1+p.pdiblcb*body)<=hi(c(.1)) ||
           lo(den)<=hi(c(.1)) || lo(A0)<=hi(c(.1)))throw Split{};
        {
            N u=drive(.5,p.voffcv);
            N a=u-v*L1(u*(2*K*ph+u)/(p.moin*v*sqr(K)))-c(.001);
            N rod=rt(sqr(a)+c(.004)*u);
            N inv=hi(a)<0?c(.002)*u/(rod-a):pos((a+rod)/2);
            N A=A0*Cfac/den,vs=inv/A;
            if(lo(A)<=1 || lo(u)<=0 || lo(surface-u)<=0)throw Split{};
            N t=inc([&](N d,N neg){
                N j=c(.02);
                return 2*d/(d-neg+j+rt(sqr(d+neg+j)-4*j*neg));
            },V,-vs);
            N y=cut(1-t,0,1),area=W*L*centro(u)*inv;
            auto part=[&](bool src){
                return inc([&](N w){
                    N top=src?6+w*(12+w*(8+w*4)):4+w*(8+w*(12+w*6));
                    return top/(15*sqr(w+1));
                },y);
            };
            r.q[0]=junction(D,false)-overlap(gd)-area*part(swapped);
            r.q[2]=junction(S,true)-overlap(gs)-area*part(!swapped);
            {
                N link=c(.001)*p.toxp;
                N width=inc([&](N x){
                    N j=lD*(1-Ex(ac*x))-link;
                    return lD-(j+rt(sqr(j)+4*link*lD))/2;
                },norm);
                N C=W*L*Cp/(1+Cp*width/eps);
                N sub=K*(rt(sqr(K)/4+pos(surface-u))-K/2);
                N unit=inc([](N x){return 2*(1+x+x*x)/(3*(1+x));},y);
                r.q[1]=C*(sub-acc)+area*(1-(1-unit)/A)+overlap(gd)+overlap(gs)+p.cgbo*L*G;
            }
            for(auto &q:r.q)q=q*1e15;
        }
        N u=drive(m,p.voff),field=(u+2*th)/p.toxe;
        N A=(A0-bcoef*p.ags*u*Rl*Rl*Rl)/den;
        N mu=mob/(1+field*(ua+ub*field+uc*body));
        N E=2*vel*L/mu,w=u+2*v;
        if(lo(A)<=hi(c(.1))||lo(E)<=0||lo(w)<=0||lo(surface-u)<=0||lo(u)<=0)throw Split{};
        N f=inc([](N y,N j){
            N b=1+y+3*j;
            return 2*(y+2*j)/(b+rt(sqr(1+y)+j*(6+2*y+j)));
        },A*E/w,A*z);
        N sat=f*w/A,delta=p.delta;
        auto rad=[&](N d,N a){return rt(sqr(a-d-delta)+4*delta*a);};
        N d=inc([&](N t,N a){return 2*t*a/(t+a+delta+rad(t,a));},V,sat);
        N extra=inc([&](N t,N k){
            return 2*delta*t/(delta-k-t+rad(t,-k));
        },V,-sat);
        // The rationalized excess can lose precision for large Vds.
        extra=pos(extra);
        N Eav=(E+sat+2*z*u*(1-f/2))/(1+A*z);
        N channel=mu*centro(u)*(W/L)*u*cut(1-d*A/(2*w),.5,1)/(1+d/E);
        N conduct=inc([&](N x){return x/(1+x*rds);},channel);
        N part=w/(w+p.fprout*rt(L)),pv=1+p.pvag*u/E;
        N cl=part*pv*(1+rds*conduct)*(1+sat/E)*L/(p.pclm*len);
        if(lo(cl)<=0||lo(Eav)<=0)throw Split{};
        N increase=inc([](N x,N a){return -L1(-a*x)/a;},extra/Eav,-cl);
        if(lo(extra)<=hi(c(1e-10)))increase=join(increase,L1(big/Eav)/big);
        N dibl=w*pv/((1+f)*out*(1+p.pdiblcb*body));
        N dits=part*(1+(1+p.pditsl*L)*Ex(p.pditsd*V))/p.pdits;
        N main=d*conduct*(1+increase)*(1+extra/dibl)*(1+extra/dits);
        auto tail=[&](N arg,N floor){
            N threshold=arg/34;
            if(hi(extra)<lo(threshold))return floor;
            N val=Ex(-arg/cut(extra,lo(threshold),hi(extra)));
            return lo(extra)>hi(threshold)?val:join(val,floor);
        };
        N id=main*(1+extra*p.pscbe2/L*tail(p.pscbe1*len,1/big));
        N impact=main*extra*(p.alpha0/L+p.alpha1)*tail(p.beta0,small);
        N tox=u+K*(rt(sqr(K)/4+pos(surface-u))-K/2);
        auto barrier=[&](N x,N pref,N a,N b,N k){return clip(pref*(a-b*x)*(1+k*x));};
        N ig=pre*L*g*v*L1(clip((g-vth)/v))*barrier(tox,ba,p.aigc,p.bigc,p.cigc);
        auto edgeI=[&](N x){
            N e=rt(sqr(x-edge)+c(.0001));
            return pre*p.lint*x*e*barrier(e,ba,p.aigsd,p.bigsd,p.cigsd);
        };
        auto fraction=[&](bool src){
            N e=Ex(-d);
            N num=src?d-1+e:1-e*(1+d);
            N r=(num+c(.0001))/(sqr(d)+c(.0002));
            return cut(r,lo(e/2),.5);
        };
        auto leak=[&](N j,N arg){
            N x=pos((arg-p.egidl)/(3*N(p.toxe))),cross=p.bgidl/N(100);
            N tail=c(3.720075976e-44);
            if(hi(x)>=lo(cross)){
                N y=Ex(-p.bgidl/cut(x,lo(cross),hi(x)));
                tail=lo(x)>hi(cross)?y:join(y,tail);
            }
            N satJ=inc([&](N vj){N c3=vj*vj*vj;return c3/(c(p.cgidl)+c3);},pos(j));
            return c(1e-6)*p.agidl*x*tail*satJ;
        };
        auto diode=[&](N j,bool src){
            N area=src?c(1.1e-13):c(1e-13),wall=src?c(.2e-6):c(.3e-6);
            N baseline=scaleJ*(area*p.jsd+wall*p.jswd+c(1e-6)*p.jswgd);
            if(hi(-j/v)>=34||hi(baseline*(Ex(-j/v)-1))>=lo(c(.01)))throw Split{};
            return baseline*(1-clip(-j/v));
        };
        r.i[0]=(swapped?-id:id+impact)+diode(D,false)+leak(D,D-S-polyGate(gs))
            -edgeI(gd)-ig*fraction(swapped);
        r.i[2]=(swapped?id+impact:-id)+diode(S,true)+leak(S,S-D-polyGate(gd))
            -edgeI(gs)-ig*fraction(!swapped);
        {
            auto soften=[&](N a,N b){
                N x=a/(v*b);
                if(lo(x)>34)return a;
                N q=v*b*L1(clip(x));
                return hi(x)<34?q:join(q,a);
            };
            N bg=-c(7.45669e11)*p.toxe;
            N gb=c(4.97232e-7)*W*L*(g-body)/sqr(N(p.toxe))*(
                soften(-norm,p.nigbacc)*barrier(acc,bg,p.aigbacc,p.bigbacc,p.cigbacc)
                +c(.75610)*soften(tox-p.eigbinv,p.nigbinv)*barrier(tox,bg*c(1.31724),p.aigbinv,p.bigbinv,p.cigbinv));
            r.i[1]=gb+edgeI(gd)+edgeI(gs)+ig*(fraction(false)+fraction(true));
        }
        for(auto &x:r.i)x=x*1000;
        return r;
    }
};
