// Timing-table question. Single gates and the two-gate carry-out cone (Gbar=NAND(A31,B31), Cout=NAND(Gbar,T)) with chosen loads, midpoint shunt, input ramp.
// Uses the point law directly (no tables of the device), dt by argument. Reports the single-input table's answer with FINE slew and load, and the true both-switch time.
#include <normalized.hpp>
#include <vector>
#include <map>
#include <cstdio>
#include <functional>
using namespace std;const double V=970;
struct Law{Mos n,p;void at(int pm,double d,double g,double s,double*r)const{Out o=(pm?p:n).norm(d*1e-3,g*1e-3,s*1e-3);for(int k=0;k<3;k++)r[k]=o.q[k].v*1e3,r[3+k]=o.i[k].v*1e3;}};
using Wave=function<double(double)>;
struct Cross{double t30=0,t50=0,t70=0;double slew()const{return 2.5*(t70-t30);}};
// chain of up to 2 NANDs; second one's other pin held at V; extra: receivers as real gates (count) with outputs held at `ro`
struct Res{Cross g,c;};
Res run(const Law&L,double C1,double C2,double M,Wave A,Wave B,double a0,double b0,bool real,double dt,double tend,bool gateAlone){
  double y=(a0>.5*V&&b0>.5*V)?0:V,x=(a0>.5*V&&b0<.5*V)?V:0,z=y>V/2?0:V,w=0;if(z<1&&y>V/2)w=0;
  double Q[4],F[4],q[4],f[4];
  auto ev=[&](double a,double b){double r[6];q[0]=C1*y;q[1]=M*x;q[2]=C2*z;q[3]=M*w;f[0]=f[1]=f[2]=f[3]=0;
    auto nand=[&](double yy,double xx,double aa,double bb,int k){L.at(1,V-yy,V-aa,0,r);q[k]-=r[0];f[k]+=r[3];L.at(1,V-yy,V-bb,0,r);q[k]-=r[0];f[k]+=r[3];L.at(0,yy,aa,xx,r);q[k]+=r[0];f[k]-=r[3];q[k+1]+=r[2];f[k+1]-=r[5];L.at(0,xx,bb,0,r);q[k+1]+=r[0];f[k+1]-=r[3];};
    nand(y,x,a,b,0);
    if(!gateAlone){nand(z,w,y,V,2);
      L.at(1,V-z,V-y,0,r);q[0]-=r[1];f[0]+=r[4];L.at(0,z,y,w,r);q[0]+=r[1];f[0]-=r[4];
      if(real){ // the second receiver on Gbar is a lower NAND pin (parity logic): p to a node, n to a midpoint; hold them at their final side
        L.at(1,0,V-y,0,r);q[0]-=r[1];f[0]+=r[4];L.at(0,0,y,0,r);q[0]+=r[1];f[0]-=r[4];}}};
  ev(A(0),B(0));for(int k=0;k<4;k++)Q[k]=q[k],F[k]=f[k];
  Res R;bool fall=y>V/2;double py=y,pz=z;double*v[4]={&y,&x,&z,&w};double cc[4]={C1+6,M+6,C2+6,M+6};
  auto see=[&](Cross&c,double p,double n,double t,bool dn){double P=dn?V-p:p,N=dn?V-n:n;double th[3]={.3*V,.5*V,.7*V};double*h[3]={&c.t30,&c.t50,&c.t70};for(int k=0;k<3;k++)if(!*h[k]&&N>=th[k]&&P<th[k])*h[k]=t+dt*(th[k]-P)/(N-P);};
  double g[4]={};
  for(double t=0;t<tend;t+=dt){double a=A(t+dt),b=B(t+dt);double ov[4],of[4];
    for(int it=0;it<60;it++){ev(a,b);double e=0;for(int k=0;k<(gateAlone?2:4);k++){double res=Q[k]-q[k]+.5*dt*(F[k]+f[k]);
        if(it){double dv=*v[k]-ov[k];if(abs(dv)>1e-7){double s=-(f[k]-of[k])/dv;g[k]=min(8.,max(0.,s));}}
        ov[k]=*v[k];of[k]=f[k];double d=res/(cc[k]+.5*dt*g[k]);d=max(-60.,min(60.,d));*v[k]+=d;e=max(e,abs(d));}
      if(e<1e-5)break;if(it==59&&e>.05){fprintf(stderr,"no convergence %g\n",e);exit(1);}}
    ev(a,b);for(int k=0;k<4;k++)Q[k]=q[k],F[k]=f[k];see(R.g,py,y,t,fall);see(R.c,pz,z,t,!fall);py=y;pz=z;if(R.g.t70&&(gateAlone||R.c.t70))break;}
  return R;}
int main(int c,char**v){Law L{Mos(v[1],true,85,Opt{}),Mos(v[1],false,85,Opt{})};double dt=atof(v[2]);
  auto up=[](double s){return [s](double t){return V*min(1.,t/s);};};auto dn=[](double s){return [s](double t){return V*(1-min(1.,t/s));};};Wave one=[](double){return V;};
  auto table=[&](double C1,double C2,double M,double s,double cpin,bool say){ // what a perfect single-input table would answer
    double h=min(dt,s/50);auto hh=[&](double w){return max(.02,min(dt,w/50));};(void)h;
    double T=s*4+C1*30+500;
    auto a=run(L,C1+2*cpin,0,M,up(s),one,0,V,false,hh(s),T,true).g,b=run(L,C1+2*cpin,0,M,one,up(s),V,0,false,hh(s),T,true).g;
    double arr=max(a.t50,b.t50),sl=max(a.slew(),b.slew());
    auto o=run(L,C2,0,M,dn(sl),one,V,V,false,hh(sl),sl*4+C2*30+500,true).g;double worst=arr+o.t50-.5*sl;
    if(say)printf("   exact entries: Gbar delay upper %.1f lower %.1f slew %.0f/%.0f, second delay %.1f\n",a.t50-s/2,b.t50-s/2,a.slew(),b.slew(),o.t50-.5*sl);return worst;};
  auto real=[&](double C1,double C2,double M,double s){double h=max(.02,min(dt,s/50));double T=s*4+(C1+C2)*30+500;Res r[3]={run(L,C1,C2,M,up(s),up(s),0,0,true,h,T,false),run(L,C1,C2,M,up(s),one,0,V,true,h,T,false),run(L,C1,C2,M,one,up(s),V,0,true,h,T,false)};return array<double,6>{r[0].c.t50,r[1].c.t50,r[2].c.t50,r[0].g.t50,r[1].g.t50,r[2].g.t50};};
  string m=v[3];
  if(m=="case"){double t=table(240,240,50,8000,2,true);auto r=real(240,240,50,8000);printf("package case: no-interpolation table %.2f ps; both %.1f upper %.1f lower %.1f; miss %.1f\n",t,r[0],r[1],r[2],r[0]-t);
    for(double cp:{1.,2.,3.}){t=table(240,240,50,8000,cp,false);printf("  receiver cap %.0f fF: table %.2f\n",cp,t);}}
  else{printf("C_fF  mid_fF  ramp_ps | table  both  upper-only lower-only (ps from input midpoint) | table miss ps, %% of table, both-minus-later-single\n");
    struct Z{double C,M,s;};vector<Z> z;if(m=="slew")z={{240,50,12},{240,50,100},{240,50,500},{240,50,1000},{240,50,2000},{240,50,4000},{240,50,8000}};
    else z={{240,1,8000},{10,1,20},{10,1,100},{10,1,300},{4,1,20},{4,1,100},{4,1,300},{20,1,50},{20,1,670}};
    for(auto&q:z){double t=table(q.C,q.C,q.M,q.s,2,false);auto r=real(q.C,q.C,q.M,q.s);double h=q.s/2;printf("%5g %5g %6g | %8.2f %8.2f %8.2f %8.2f | %8.2f %6.1f%% %8.2f\n",q.C,q.M,q.s,t-h,r[0]-h,r[1]-h,r[2]-h,r[0]-t,100*(r[0]-t)/(t-h),r[0]-max(r[1],r[2]));}}
}
