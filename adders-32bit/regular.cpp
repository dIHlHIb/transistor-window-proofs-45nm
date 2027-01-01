// Derivatives only of terminal charge. The directional component ranges
// over every simultaneous voltage velocity of infinity norm <= 1 V/unit.
#include "finger.hpp"
#include "deck.hpp"
struct J{
    R x,d;
    J(double v):x(v),d(0){}
    J(R v,R s=0):x(v),d(s){}
};
J operator-(J a){return {-a.x,-a.d};}
J operator+(J a,J b){return {a.x+b.x,a.d+b.d};}
J operator-(J a,J b){return a+(-b);}
J operator*(J a,J b){return {a.x*b.x,a.d*b.x+b.d*a.x};}
J operator/(J a,J b){R t=a.x/b.x;return {t,(a.d-t*b.d)/b.x};}
J root(J a){R x=rt(a.x);return {x,a.d/(2*x)};}
J expJ(J a){R x=Ex(a.x);return {x,x*a.d};}
J logJ(J a){return {L1(a.x),a.d/(1+a.x)};}
J soft(J a){
    R e=Ex(a.x);
    return {L1(e),cut(e/(1+e),0,1)*a.d};
}
R mag(R x){return R(max(-x.a,x.b));}
struct Regular:Finger<R>{
    using Finger<R>::Finger;
    // vDrop >= 0, low = min(source,drain), r=gate-low.
    array<R,3> bound(R low,R r,R vDrop)const{
        R unit{-1,1},two{-2,2},frac{0,1};
        J V(vDrop,two),g(polyGate(r),two);
        R bx=inc([&](R x){
            R a=x+30-c(.001),b=(a+rt(sqr(a)+c(.12)))/2-30;
            R k=c(.95)*phi,t=k-b-c(.001);
            return k-(t+rt(sqr(t)+c(.004)*k))/2;
        },-low);
        J body(bx,unit),psi=root(J(phi)-body),xd=J(l0)*psi/ph;
        J n=1+J(p.nfactor*eps)/(J(Cox)*xd),s=n*v;
        J sh=expJ(J(p.dvt1*L)/(root(J(eps)*xd/Cox)*(1+p.dvt2*body)));
        J shift=sh/((sh-1)*(sh-1)+J(2*small)*sh);
        J th=J(vth)+J(K)*(psi-ph)-J(K2)*body-J(built-phi)*shift-J(eta)*V+dV+
             J(p.kt2*h)*body+s*logJ(J(p.dvtp0/L)*(1+expJ(-p.dvtp1*V)));
        J ov=g-th;
        J u=s*soft(.5*ov/s)/(.5+n*Cox*l0/eps*expJ((p.voffcv-.5*ov)/s));
        J A=(1+(J(K)/(2*psi)+K2)*J(L)/(J(L)+2*root(p.xj*xd)))*Cfac/(1+p.keta*body);
        if(lo(u.x)<=0||lo(A.x)<=1)throw Split{};
        R a=u.x-v*L1(u.x*(2*K*ph+u.x)/(p.moin*v*sqr(K)))-c(.001);
        R rod=rt(sqr(a)+c(.004)*u.x);
        R iv=hi(a)<0?c(.002)*u.x/(rod-a):pos((a+rod)/2);
        R da=1-v*2*(K*ph+u.x)/(p.moin*v*sqr(K)+u.x*(2*K*ph+u.x));
        J inv(iv,(cut((1+a/rod)/2,0,1)*da+c(.001)/rod)*u.d);
        J vs=inv/A;
        R j=c(.02);
        R t=cut(inc([&](R d,R neg){
            return 2*d/(d-neg+j+rt(sqr(d+neg+j)-4*j*neg));},V.x,-vs.x),0,1);
        R y=cut(1-t,0,1);
        R dy=(t*vs.d-V.d)*sqr(y)/(j+vs.x*sqr(y));
        R cen=centro(u.x),pwr=powr((u.x+dw)/(R(200000000)*p.toxp),c(.7));
        R dc=sqr(cen)*c(1.9e-9)*c(.7)*pwr/((u.x+dw)*sqr(1+pwr)*eps);
        J area=J(W*L)*J(cen,dc*u.d)*inv;
        R norm=g.x-body.x-fb,dnorm=g.d-body.d;
        R acc=inc([&](R x){R a=x-c(.02);return (a+rt(sqr(a)-c(.08)*fb))/2;},-norm);
        R surface=inc([&](R x){return (x-c(.02)+rt(sqr(x+c(.02))-c(.08)*fb))/2;},norm);
        R link=c(.001)*p.toxp,hc=lD*(1-Ex(ac*norm))-link,hd=rt(sqr(hc)+4*link*lD);
        R width=inc([&](R x){
            R k=lD*(1-Ex(ac*x))-link;
            return lD-(k+rt(sqr(k)+4*link*lD))/2;
        },norm);
        R slope=hi(hc)<0?2*link*lD/(hd*(hd-hc)):cut((1+hc/hd)/2,0,1);
        R dwid=slope*lD*Ex(ac*norm)*ac*dnorm;
        R C=W*L*Cp/(1+Cp*width/eps),dC=-C*Cp*dwid/(eps+Cp*width);
        R sr=rt(sqr(K)/4+pos(surface-u.x)),sub=K*(sr-K/2);
        R dsub=K*frac*(frac*dnorm-u.d)/(2*sr);
        R unitq=2*(1+y+sqr(y))/(3*(1+y)),du=2*y*(2+y)*dy/(3*sqr(1+y));
        J gate=J(C,dC)*J(sub-acc,dsub+frac*dnorm)+area*(1-(1-J(unitq,du))/A);
        R overlap=2*W*(p.cgdo+fringe+p.cgdl);
        R qg=mag(gate.d)+2*overlap+mag(p.cgbo*L);
        // At either orientation either partition is possible.
        R channel=0;
        for(bool src:{false,true}){
            R top=src?6+y*(12+y*(8+y*4)):4+y*(8+y*(12+y*6));
            R dt=src?12+y*(16+12*y):8+y*(24+18*y);
            J part(top/(15*sqr(y+1)),(dt-2*top/(y+1))*dy/(15*sqr(y+1)));
            channel=join(channel,mag((area*part).d));
        }
        auto diff=[&](bool src){
            R Cb=(src?c(1.1e-13)*p.cjs:c(1e-13)*p.cjd)*bot;
            R Cs=(src?c(.2e-6)*p.cjsws+c(1e-6)*p.cjswgs:c(.3e-6)*p.cjswd+c(1e-6)*p.cjswgd)*side;
            return channel+overlap+Cb*(1+c(.205)/pb)+Cs*(1+c(.205)/psw);
        };
        return {diff(false)*1e15,qg*1e15,diff(true)*1e15};
    }
};
using B=array<R,3>;
int calls=0;
double worst[3][3]{};
void cover(const Regular&f,int type,B z,int depth=0){
    try{
        calls++;
        auto r=f.bound(z[0],z[1],z[2]);
        // D, G, S. 12 fF per pin suffices on every node.
        for(auto x:r)if(!(hi(x)<12))throw Split{};
        for(int i=0;i<3;i++)worst[type][i]=max(worst[type][i],hi(r[i]));
        return;
    }catch(Split const&){
        if(depth>=18)throw runtime_error("subdivision");
        int i=0;
        auto width=[&](int k){return (hi(z[k])-lo(z[k]))*(k==2?.35:1);};
        for(int j=1;j<3;j++)if(width(j)>width(i))i=j;
        B b=z;
        z[i].b=b[i].a=(lo(z[i])+hi(z[i]))/2;
        cover(f,type,z,depth+1);
        cover(f,type,b,depth+1);
    }
}
int main(){
    environment();
#ifdef WIDE
    constexpr int floorT=0, maxV=1030;
#else
    constexpr int floorT=80, maxV=975;
#endif
    for(int k=0;k<3;k++){
      for(int temp=floorT;temp<85;temp+=5){
        Regular f(k==1,R(temp,temp+5));
        require(f.p.cgdl>=0&&lo(f.K)>0&&lo(f.ac)>0,"signs");
        // Independent cover in (lower terminal, raw G minus lower, drop).
        int lmin=-205,lmax=k==2?maxV+100:0;
        for(int l=lmin;l<lmax;l+=80){
            int h=min(l+80,lmax);
            for(int g=-135-h;g<maxV+135-l;g+=60)for(int d=0;d<maxV+205-l;d+=200)
                cover(f,k,{R(l,h)/1000,R(g,g+60)/1000,cut(R(d,d+200)/1000,0,2)});
        }
      }
        cout<<k<<" "<<calls<<" boxes, upper fF";
        for(double x:worst[k])cout<<" "<<x;
        cout<<endl;
    }
}
