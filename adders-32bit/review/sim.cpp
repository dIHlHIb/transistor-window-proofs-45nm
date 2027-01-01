// Whole-adder simulator (floating, implicit trapezoid on total charge, event driven). Reviewer's own; tests bounds by search.
// Every device sees actual neighbour voltages: receivers' gate charge uses the receivers' own drain/source.
#include <normalized.hpp>
#include <vector>
#include <array>
#include <map>
#include <random>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;
[[noreturn]] void die(const string&s){fprintf(stderr,"FAIL %s\n",s.c_str());exit(1);}
struct P7{float v[7];}; // qD qG qS (aC) iD iG iS (uA)
const double LO=-250,HI=1330;
struct T2{double st;int n;vector<P7> t;void at(double d,double g,double*r)const{double a=(d-LO)/st,b=(g-LO)/st;int i=min(n-2,max(0,int(a))),j=min(n-2,max(0,int(b)));a-=i;b-=j;
  const P7*p=&t[size_t(i)*n+j],*q=p+n;for(int k=0;k<6;k++)r[k]=(1-a)*((1-b)*p[0].v[k]+b*p[1].v[k])+a*((1-b)*q[0].v[k]+b*q[1].v[k]);}};
struct T3{double st;int n;vector<P7> t;void at(double d,double g,double s,double*r)const{double a=(d-LO)/st,b=(g-LO)/st,c=(s-LO)/st;int i=min(n-2,max(0,int(a))),j=min(n-2,max(0,int(b))),l=min(n-2,max(0,int(c)));a-=i;b-=j;c-=l;
  for(int k=0;k<6;k++)r[k]=0;for(int x=0;x<2;x++)for(int y=0;y<2;y++){double w=(x?a:1-a)*(y?b:1-b);const P7*p=&t[(size_t(i+x)*n+j+y)*n+l];for(int k=0;k<6;k++)r[k]+=w*((1-c)*p[0].v[k]+c*p[1].v[k]);}}};
struct Lib{T2 n,p;T3 u;void make(const char*card,double T){Mos N(card,true,T,Opt{}),Pp(card,false,T,Opt{});char f[99];snprintf(f,99,"b/sim_%g.bin",T);
  auto pt=[](const Mos&m,double d,double g,double s){Out o=m.norm(d*1e-3,g*1e-3,s*1e-3);P7 r{};for(int k=0;k<3;k++){r.v[k]=o.q[k].v*1e3;r.v[3+k]=o.i[k].v*1e3;}return r;};
  n.st=p.st=4;n.n=p.n=int((HI-LO)/4)+1;u.st=12.5;u.n=int((HI-LO)/12.5)+1;n.t.resize(size_t(n.n)*n.n);p.t=n.t;u.t.resize(size_t(u.n)*u.n*u.n);
  FILE*F=fopen(f,"rb");if(F){size_t k=fread(n.t.data(),28,n.t.size(),F)+fread(p.t.data(),28,p.t.size(),F)+fread(u.t.data(),28,u.t.size(),F);fclose(F);if(k==n.t.size()*2+u.t.size())return;}
  for(int i=0;i<n.n;i++)for(int j=0;j<n.n;j++){n.t[size_t(i)*n.n+j]=pt(N,LO+4*i,LO+4*j,0);p.t[size_t(i)*n.n+j]=pt(Pp,LO+4*i,LO+4*j,0);}
  for(int i=0;i<u.n;i++)for(int j=0;j<u.n;j++)for(int l=0;l<u.n;l++)u.t[(size_t(i)*u.n+j)*u.n+l]=pt(N,LO+u.st*i,LO+u.st*j,LO+u.st*l);
  F=fopen(f,"wb");fwrite(n.t.data(),28,n.t.size(),F);fwrite(p.t.data(),28,p.t.size(),F);fwrite(u.t.data(),28,u.t.size(),F);fclose(F);}};
struct Gate{int y,a,b,fan;char op;int x;double C,M;double o[4];vector<pair<int,int>> rc;}; // o: gate shifts pa,pb,na,nb; rc: (receiver gate, pin)
struct Sim{
  Lib*L;double V;vector<Gate> g;vector<int> out;vector<double> v,Q,F;vector<int> drv;vector<double> mv;
  void net(const string&f){FILE*Z=fopen(f.c_str(),"r");char l[4096];int n;if(!Z||!fgets(l,4096,Z)||fscanf(Z," gates %d",&n)!=1)die(f);int top=0;
    for(int i=0;i<n;i++){Gate h{};if(fscanf(Z,"%d %c %d %d %d",&h.y,&h.op,&h.a,&h.b,&h.fan)!=5)die("g");h.C=h.op=='L'?960:240;h.M=50;g.push_back(h);top=max(top,h.y);}
    if(fscanf(Z," outputs")==EOF)die("o");int y;while(fscanf(Z,"%d",&y)==1)out.push_back(y);fclose(Z);
    for(auto&h:g)h.x=h.op=='I'?-1:++top;v.assign(top+1,0);Q=F=mv=v;drv.assign(top+1,-1);for(int i=0;i<n;i++)drv[g[i].y]=i;
    for(int i=0;i<n;i++){auto&h=g[i];if(drv[h.a]>=0)g[drv[h.a]].rc.push_back({i,0});if(h.op!='I'&&drv[h.b]>=0)g[drv[h.b]].rc.push_back({i,1});}
    for(auto&h:g)if(int(h.rc.size())!=h.fan)die("fan");}
  // totals at gate h's nodes: q[2], f[2]
  void eval(const Gate&h,double*q,double*f)const{double r[6];double y=v[h.y],a=v[h.a];q[0]=h.C*y;f[0]=0;q[1]=f[1]=0;
    L->p.at(V-y,V-a-h.o[0],r);q[0]-=r[0];f[0]+=r[3];
    if(h.op=='I'){L->n.at(y,a+h.o[2],r);q[0]+=r[0];f[0]-=r[3];}
    else{double b=v[h.b],x=v[h.x];q[1]=h.M*x;L->p.at(V-y,V-b-h.o[1],r);q[0]-=r[0];f[0]+=r[3];
      L->u.at(y,a+h.o[2],x,r);q[0]+=r[0];f[0]-=r[3];q[1]+=r[2];f[1]-=r[5];
      L->n.at(x,b+h.o[3],r);q[1]+=r[0];f[1]-=r[3];}
    for(auto&z:h.rc){auto&k=g[z.first];L->p.at(V-v[k.y],V-y-k.o[z.second],r);q[0]-=r[1];f[0]+=r[4];
      if(k.op=='I')L->n.at(v[k.y],y+k.o[2],r);else if(z.second==0)L->u.at(v[k.y],y+k.o[2],v[k.x],r);else L->n.at(v[k.x],y+k.o[3],r);
      q[0]+=r[1];f[0]-=r[4];}}
};
struct Env{double dt;map<int,array<vector<float>,2>> e;bool ok=false;Env(const char*f){FILE*Z=fopen(f,"rb");if(!Z)return;int m;if(fread(&m,4,1,Z)!=1||fread(&dt,8,1,Z)!=1)die("env");for(int i=0;i<m;i++){int w,n;if(fread(&w,4,1,Z)!=1)die("e");for(int s=0;s<2;s++){if(fread(&n,4,1,Z)!=1)die("e");auto&z=e[w][s];z.resize(n);if(int(fread(z.data(),4,n,Z))!=n)die("e");}}fclose(Z);ok=true;}};
int main(int c,char**w){ // card net env shape|- cases seed dt mode deadline(ps)
  if(c<10)die("args");string mode=w[8];int cases=atoi(w[5]);double dt=atof(w[7]),dead=atof(w[9]);Env E(w[3]);bool rip=strstr(w[2],"ripple");
  vector<array<int,2>> shape;if(w[4][0]!='-'){FILE*Z=fopen(w[4],"r");int t,a,b;while(fscanf(Z,"%d %d %d",&t,&a,&b)==3)shape.push_back({a,b});fclose(Z);}
  Lib L[2];L[0].make(w[1],80);L[1].make(w[1],85);mt19937_64 R(atoll(w[6]));auto U=[&](double a,double b){return a+(b-a)*((R()>>11)*0x1p-53);};
  Sim S;S.net(w[2]);double worst37=0,worst60=0,mine=1e9,theirs=1e9;long viol=0,glitch=0,multi=0,cross3=0;unsigned wo[4]={};int mw=0,tw=0;double t0=clock();int hist[5]={};
  for(int k=0;k<cases;k++){
    unsigned oa=R(),ob=R(),na=R(),nb=R();int kind=k%6;
    if(kind==1||kind==2){int len=kind==1?31:int(U(8,31));oa=~0u<<1;ob=0;na=~0u;nb=1;int s=int(U(0,31-len+.99));unsigned m=len>=31?~0u:((1u<<(len+1))-1)<<s;unsigned r=R();oa=(oa<<s&m)|(r&~m);na=m|(r&~m);ob=R()&~m;nb=(1u<<s)|(ob&~m);if(U(0,1)<.5){swap(oa,na);swap(ob,nb);}}
    if(kind==3){ob=~oa;nb=~na;if(U(0,1)<.5)nb+=1;} // all-propagate words: carry-in decided at the bottom
    if(kind==4){oa=U(0,1)<.5?0:~0u;ob=U(0,1)<.5?0:~0u;na=~0u;nb=1;if(U(0,1)<.5){na=0x55555555u<<int(U(0,2));nb=~na+1;}}
    if(mode=="witness"){oa=0xfffffffe;ob=0;na=0xffffffff;nb=1;}
    if(mode=="msb"){oa=ob=0;na=nb=1u<<31;}
    S.V=mode=="random"?(U(0,1)<.5?970:975):970;S.L=&L[mode=="random"?int(R()%2):1];int nn=S.v.size();
    vector<double> dur(64,8000);double ds=U(0,1);if(mode=="random")for(auto&z:dur)z=ds<.4?8000:ds<.7?(U(0,1)<.5?12:8000):U(12,8000);
    vector<int> o(nn,0),f(nn,0);for(int i=0;i<32;i++){o[2*i]=oa>>i&1;o[2*i+1]=ob>>i&1;f[2*i]=na>>i&1;f[2*i+1]=nb>>i&1;S.v[2*i]=o[2*i]*S.V;S.v[2*i+1]=o[2*i+1]*S.V;}S.v[64]=0;
    int init=mode=="random"?int(R()%3):0,off=mode=="random"?int(R()%4):0; // init 0 stated rule, 1 random stack nodes, 2 everything random in the rails. off 0/1 slow, 2 random signs, 3 uniform
    for(auto&h:S.g){int A=o[h.a],B=h.op=='I'?1:o[h.b];o[h.y]=!(A&&B);int fa=f[h.a],fb=h.op=='I'?1:f[h.b];f[h.y]=!(fa&&fb);
      S.v[h.y]=init==2?U(0,S.V):o[h.y]*S.V;if(h.x>=0)S.v[h.x]=init?U(0,S.V):(A&&!B)*S.V;
      double s=0;if(mode=="witness"){if(!rip)s=o[h.y]==f[h.y]?0:o[h.y]?-25:25;else{int sl=(h.y-64)%12;if(h.y==68||(sl==11&&h.y!=75))s=-25;if(sl==0)s=25;}}
      else if(mode=="random"&&off<2)s=f[h.y]?25:-25; // rising output: weak p; falling: weak n
      for(auto&z:h.o)z=off<2?s:off==2?(U(0,1)<.5?-25:25):U(-25,25);}
    if(unsigned(0)!=0)die("");{unsigned long long sum=(unsigned long long)na+nb;for(int i=0;i<33;i++)if(f[S.out[i]]!=int(sum>>i&1))die("logic");}
    int G=S.g.size();vector<char> awake(G,1);vector<int> cool(G,0);for(auto&h:S.g){double q[2],F[2];S.eval(h,q,F);S.Q[h.y]=q[0];S.F[h.y]=F[0];if(h.x>=0){S.Q[h.x]=q[1];S.F[h.x]=F[1];}}
    vector<double> pv=S.v,ov(nn),oF(nn),gs(nn),err(S.g.size(),1);double last37=0,last60=0,h50=0,s50=0;vector<int> nc(33,0),side(33);for(int i=0;i<33;i++)side[i]=o[S.out[i]];
    double end=dead+2000;for(double t=0;t<end;t+=dt){
      for(int i=0;i<64;i++)if(o[i]!=f[i]){double z=min(1.,(t+dt)/dur[i]);S.v[i]=S.V*(o[i]?1-z:z);S.mv[i]=abs(S.v[i]-pv[i]);}else S.mv[i]=0;
      int cnt=0;for(int i=0;i<G;i++){auto&h=S.g[i];bool m=S.mv[h.y]>1e-3||S.mv[h.a]>1e-3||(h.x>=0&&(S.mv[h.x]>1e-3||S.mv[h.b]>1e-3));if(!m)for(auto&z:h.rc)if(S.mv[S.g[z.first].y]>.02||(S.g[z.first].x>=0&&S.mv[S.g[z.first].x]>.02)){m=true;break;}
        if(m||t<100)cool[i]=6;else if(cool[i])cool[i]--;awake[i]=cool[i]>0;cnt+=awake[i];}
      if(!cnt&&t>8000)break;
      for(int it=0;it<25;it++){double e=0;for(int i=0;i<G;i++)if(awake[i]&&(!it||err[i]>4e-3)){auto&h=S.g[i];double q[2],F[2];S.eval(h,q,F);double big=0;
          for(int m=0;m<(h.x>=0?2:1);m++){int n=m?h.x:h.y;double c=m?h.M+5:h.C+4;
            if(it){double dv=S.v[n]-ov[n];if(abs(dv)>1e-6)gs[n]=min(6.,max(0.,(oF[n]-F[m])/dv));}
            ov[n]=S.v[n];oF[n]=F[m];double d=(S.Q[n]-q[m]+.5*dt*(S.F[n]+F[m]))/(c+.5*dt*gs[n]);d=max(-150.,min(150.,d));S.v[n]+=d;big=max(big,(m?.2:1)*abs(d));}
          err[i]=big;e=max(e,big);}
        if(e<2e-2)break;if(it==24&&e>.5)die("converge");
        if(it==2)for(auto&z:err)z=1;}
      for(int i=0;i<G;i++)if(awake[i]){auto&h=S.g[i];double q[2],F[2];S.eval(h,q,F);S.Q[h.y]=q[0];S.F[h.y]=F[0];if(h.x>=0){S.Q[h.x]=q[1];S.F[h.x]=F[1];}
        for(int n:{h.y,h.x})if(n>=0){S.mv[n]=abs(S.v[n]-pv[n]);}
        double y=S.v[h.y],T=t+dt;int b=f[h.y]; // compare at the END point T, which lies in closed slabs on both sides: use the later one
        if(E.ok){auto&z=E.e[h.y][b];double lim=z[min(z.size()-1,size_t(T/E.dt))];double s=b?y-lim:lim-y;if(s<mine)mine=s,mw=h.y;if(s<-.5)viol++;}
        if(rip&&shape.size()&&((h.y-64)%12==11||(h.y-64)%12==0)&&h.y<440){int bit=(h.y-64)/12;double s0=8000+2480+bit*3760+((h.y-64)%12==11?1880:0);if(T>=s0){int j=min<int>(shape.size()-1,int((T-s0)/4));double er=shape[j][b],s=b?y-(975-er):er-y;if(s<theirs)theirs=s,tw=h.y;if(s<-.5)viol++;}}
      }
      for(int i=0;i<33;i++){int n=S.out[i];double y=S.v[n],T=t+dt;bool b=f[n];if(b?y<.7*S.V:y>.3*S.V)last37=T;if(b?y<915:y>60)last60=T;int sd=y>.5*S.V;if(sd!=side[i]){side[i]=sd;nc[i]++;}
        if(i==(rip?32:31)&&(b?y>=.5*S.V:y<=.5*S.V)&&!h50){double p=pv[n];h50=t+dt*(.5*S.V-p)/(y-p);}(void)s50;}
      for(int i=0;i<G;i++)if(awake[i]){pv[S.g[i].y]=S.v[S.g[i].y];if(S.g[i].x>=0)pv[S.g[i].x]=S.v[S.g[i].x];}for(int i=0;i<64;i++)pv[i]=S.v[i];
    }
    bool gl=false;for(int i=0;i<33;i++){int need=o[S.out[i]]!=f[S.out[i]];if(nc[i]>need)gl=true;if(nc[i]>=3)cross3++;}glitch+=gl;
    if(last60>dead||last37>dead){viol++;printf("LATE %x %x -> %x %x last37 %g last60 %g\n",oa,ob,na,nb,last37,last60);}
    if(last37>worst37){worst37=last37;wo[0]=oa;wo[1]=ob;wo[2]=na;wo[3]=nb;}worst60=max(worst60,last60);
    if(mode!="random")printf("%s V %g half %.1f last outside 30/70 %.1f\n",mode.c_str(),S.V,h50,last37);
  }
  printf("%s %s cases %d seed %s dt %g: latest outside 30/70 %.0f, outside 60/915 mV %.0f, deadline %.0f; pairs with a glitching output %ld, outputs crossing half 3+ times %ld; least margin to my envelope %.1f mV (wire %d), to package carry profile %.1f mV (wire %d); violations %ld; worst %x %x -> %x %x; cpu %.1f\n",rip?"ripple":"tree",mode.c_str(),cases,w[6],dt,worst37,worst60,dead,glitch,cross3,mine,mw,theirs,tw,viol,wo[0],wo[1],wo[2],wo[3],(clock()-t0)/CLOCKS_PER_SEC);
}
