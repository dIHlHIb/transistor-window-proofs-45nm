// Reviewer's own bound engine. No code from the package under review.
// Units: mV, fF, ps; charge aC = fF*mV; current uA = aC/ps.
// Device law: the upstream second implementation (Mos), read from a private normalized card.
// Terminal extremes: max/min over a lattice of point values (rounded outward to lattice points) plus a pad
// measured by random probes. NOT interval arithmetic: an independent numerical recomputation, not a proof.
#pragma once
#include <normalized.hpp>
#include <vector>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <memory>
#include <functional>
using std::vector;using std::array;using std::min;using std::max;using std::string;
[[noreturn]] inline void die(const string&s){fprintf(stderr,"FAIL %s\n",s.c_str());exit(1);}
struct B{double l,h;};
using V7=array<double,7>; // charge D,G,S (aC), current into device D,G,S,D+S (uA); normalized polarity
inline V7 point(const Mos&m,double d,double g,double s){
  Out o=m.norm(d*1e-3,g*1e-3,s*1e-3);V7 r;
  for(int k=0;k<3;k++){r[k]=o.q[k].v*1e3;r[3+k]=o.i[k].v*1e3;} // fC->aC, mA->uA
  r[6]=(o.i[0].v+o.i[2].v)*1e3;return r;}
struct Tab{ // segment tree over lattice points, 3 axes
  vector<double> ax[3];int n[3];vector<array<float,14>> t;array<double,7> pad{};
  size_t id(int i,int j,int k)const{return (size_t(i)*2*n[1]+j)*2*n[2]+k;}
  static void uni(vector<double>&a,double l,double h,double s){for(double x=l;x<h;x+=s)a.push_back(x);a.push_back(h);}
  void build(const vector<const Mos*>&ms,int probes){
    for(int k=0;k<3;k++)n[k]=ax[k].size();
    t.assign(size_t(8)*n[0]*n[1]*n[2],{});
    auto merge=[&](size_t a,size_t b,size_t c){for(int k=0;k<14;k++)t[a][k]=max(t[b][k],t[c][k]);};
    for(int i=0;i<n[0];i++)for(int j=0;j<n[1];j++)for(int k=0;k<n[2];k++){
      auto&c=t[id(i+n[0],j+n[1],k+n[2])];c.fill(-1e30f);
      for(auto m:ms){auto v=point(*m,ax[0][i],ax[1][j],ax[2][k]);for(int q=0;q<7;q++){c[2*q]=max(c[2*q],float(v[q]));c[2*q+1]=max(c[2*q+1],float(-v[q]));}}}
    for(int i=n[0];i<2*n[0];i++)for(int j=n[1];j<2*n[1];j++)for(int k=n[2]-1;k>0;k--)merge(id(i,j,k),id(i,j,2*k),id(i,j,2*k+1));
    for(int i=n[0];i<2*n[0];i++)for(int j=n[1]-1;j>0;j--)for(int k=1;k<2*n[2];k++)merge(id(i,j,k),id(i,2*j,k),id(i,2*j+1,k));
    for(int i=n[0]-1;i>0;i--)for(int j=1;j<2*n[1];j++)for(int k=1;k<2*n[2];k++)merge(id(i,j,k),id(2*i,j,k),id(2*i+1,j,k));
    // probe: how far can the law stick out of the corner hull inside a lattice cell?
    std::mt19937_64 r(5);std::uniform_real_distribution<double> U(0,1);array<double,7> w{};
    for(int c=0;c<probes;c++){double x[3];B b[3];
      for(int k=0;k<3;k++){double L=ax[k].front(),H=ax[k].back();x[k]=n[k]==1?L:L+U(r)*(H-L);b[k]={x[k],x[k]};}
      auto&m=*ms[c%ms.size()];auto v=point(m,x[0],x[1],x[2]);
      for(int q=0;q<7;q++)w[q]=max({w[q],v[q]-get(b[0],b[1],b[2],2*q),-v[q]-get(b[0],b[1],b[2],2*q+1)});}
    for(int q=0;q<7;q++)pad[q]=1.3*w[q];
  }
  void rng(int k,B b,int&l,int&h)const{auto&a=ax[k];if(n[k]==1){l=h=0;return;}
    if(b.l<a.front()-1e-9||b.h>a.back()+1e-9||b.h<b.l-1e-9){char s[99];snprintf(s,99,"axis %d range %g %g",k,b.l,b.h);die(s);}
    l=max(0,int(std::upper_bound(a.begin(),a.end(),b.l)-a.begin())-1);h=min(n[k]-1,int(std::lower_bound(a.begin(),a.end(),b.h)-a.begin()));if(h<l)h=l;}
  double get(B D,B G,B S,int c)const{
    int l[3],h[3];rng(0,D,l[0],h[0]);rng(1,G,l[1],h[1]);rng(2,S,l[2],h[2]);
    int nd[3][24],m[3];
    for(int k=0;k<3;k++){m[k]=0;for(int a=l[k]+n[k],b=h[k]+n[k]+1;a<b;a/=2,b/=2){if(a&1)nd[k][m[k]++]=a++;if(b&1)nd[k][m[k]++]=--b;}}
    float r=-1e30f;
    for(int i=0;i<m[0];i++)for(int j=0;j<m[1];j++){auto*p=&t[id(nd[0][i],nd[1][j],0)];for(int k=0;k<m[2];k++)r=max(r,p[nd[2][k]][c]);}
    return r+pad[c/2]+1e-6*std::abs(r);}
};
struct Dev{
  Tab n,p,u; // rail n, rail p, upper n
  Dev(const char*card,vector<double> temps,bool fine=true){
    vector<std::unique_ptr<Mos>> a,b;vector<const Mos*> N,P;
    for(double T:temps){a.emplace_back(new Mos(card,true,T,Opt{}));b.emplace_back(new Mos(card,false,T,Opt{}));N.push_back(a.back().get());P.push_back(b.back().get());}
    for(Tab*t:{&n,&p}){Tab::uni(t->ax[0],-270,1350,2.5);Tab::uni(t->ax[1],-270,1350,3);t->ax[2]={0};}
    {auto&d=u.ax[0];double q=fine?13:20;for(double x=-270;x<-64;x+=40)d.push_back(x);for(double x=-64;x<64;x+=4)d.push_back(x);for(double x=64;x<1350;x+=q)d.push_back(x);d.push_back(1350);}Tab::uni(u.ax[1],-270,1350,fine?11:20);
    auto&s=u.ax[2];for(double x=-270;x<-64;x+=40)s.push_back(x);for(double x=-64;x<100;x+=4)s.push_back(x);for(double x=100;x<300;x+=8)s.push_back(x);
    for(double x=300;x<600;x+=16)s.push_back(x);for(double x=600;x<1350;x+=40)s.push_back(x);s.push_back(1350);
    char f[200];snprintf(f,200,"b/tab_%zu_%g_%d.bin",temps.size(),temps[0],fine);Tab*all[3]={&n,&p,&u};
    if(FILE*F=fopen(f,"rb")){bool ok=true;for(Tab*t:all){for(int k=0;k<3;k++)t->n[k]=t->ax[k].size();size_t z=size_t(8)*t->n[0]*t->n[1]*t->n[2];t->t.resize(z);
        ok&=fread(t->pad.data(),8,7,F)==7&&fread(t->t.data(),56,z,F)==z;}ok&=fgetc(F)==EOF;fclose(F);if(ok)return;die("stale table");}
    n.build(N,300000);p.build(P,300000);u.build(N,300000);
    FILE*F=fopen(f,"wb");for(Tab*t:all){fwrite(t->pad.data(),8,7,F);fwrite(t->t.data(),56,t->t.size(),F);}fclose(F);
  }
};
inline double neg(double x){return -x;}
struct Cell{
  const Dev*D;bool inv;double C,M=50;int fan;B V,sh; // sh: own devices' gate shift range; receivers always +-25
  double k0[2][3]; // guard ceilings on (+q) and (-q) of Y, X, Y+X
  // cache of receiver gate terms as function of y (2 mV lattice)
  vector<array<double,4>> rc;
  B wire()const{return{-100,V.h+100};} B mid()const{return{-205,V.h+205};}
  Cell(const Dev*D,bool inv,double C,int fan,B V,B sh):D(D),inv(inv),C(C),fan(fan),V(V),sh(sh){
    k0[0][0]=C*V.h+19500;k0[1][0]=max(18500.,C*34);k0[0][1]=M*(V.h+163);k0[1][1]=M*165;k0[0][2]=k0[0][0]+k0[0][1];k0[1][2]=k0[1][0]+M*32;
    B r{-25,25};
    for(double y=-104;y<=V.h+104;y+=2){B z{y,y+2};array<double,4> a;
      for(int c=0;c<4;c++){bool cur=c>=2;int sg=c%2;
        double pp=pdev(wire(),z,r,1,cur,sg);
        double nn=max({ndev(wire(),z,r,1,cur,sg),ndev(mid(),z,r,1,cur,sg),udev(wire(),z,r,mid(),1,cur,sg)});
        a[c]=fan*(pp+nn);}
      rc.push_back(a);}
  }
  static B add(B a,B b){return{a.l+b.l,a.h+b.h};}
  B flipv(B y)const{return{V.l-y.h,V.h-y.l};}
  // contribution to node: charge +q or inflow -i for n; -q or +i for p. sg=0: max of +, sg=1: max of -
  double ndev(B y,B g,B s,int pin,bool cur,int sg)const{return D->n.get(y,add(g,s),{0,0},cur?2*(3+pin)+1-sg:2*pin+sg);}
  double pdev(B y,B g,B s,int pin,bool cur,int sg)const{return D->p.get(flipv(y),flipv(add(g,s)),{0,0},cur?2*(3+pin)+sg:2*pin+1-sg);}
  double udev(B y,B g,B s,B x,int pin,bool cur,int sg)const{return D->u.get(y,add(g,s),x,cur?2*(3+pin)+1-sg:2*pin+sg);}
  struct Box{B a,b,y,x;};
  double recv(B y,bool cur,int sg)const{if(!fan)return 0;int l=max(0,int(std::floor((y.l+104)/2))),h=min(int(rc.size())-1,int(std::floor((y.h+104)/2)));double r=-1e30;for(int i=l;i<=h;i++)r=max(r,rc[i][2*cur+sg]);return r;}
  double val(const Box&w,int dest,bool cur,int sg)const{ // dest 0 Y,1 X,2 both
    double t=0;
    if(dest!=1){t+=pdev(w.y,w.a,sh,0,cur,sg);if(inv)t+=ndev(w.y,w.a,sh,0,cur,sg);else t+=pdev(w.y,w.b,sh,0,cur,sg);t+=recv(w.y,cur,sg);}
    if(!inv){if(dest)t+=ndev(w.x,w.b,sh,0,cur,sg);
      if(cur||dest<2)t+=udev(w.y,w.a,sh,w.x,dest==0?0:dest==1?2:3,cur,sg);
      else t+=udev(w.y,w.a,sh,w.x,0,cur,sg)+udev(w.y,w.a,sh,w.x,2,cur,sg);}
    return t;}
  // tighten box by signed total charge of node nd (0 Y,1 X) <= K ; false if empty. For any split m: v<=m or v in [m,h],
  // and in the second case v <= (K + max(-qdev over [m,h]))/c. Splits are guesses, every one of them is sound.
  mutable double guess[8][2][2]={};mutable int face=7;
  bool cut(Box&w,int nd,int sg,double K)const{
    B&r=nd?w.x:w.y;double c=nd?M:C,h=sg?-r.l:r.h,l=sg?-r.h:r.l;double&g=guess[face][nd][sg];
    double m=min(h,max(l,g-.7));
    for(int j=0;j<8;j++){Box z=w;B&q=nd?z.x:z.y;if(sg)q={-h,-m};else q={m,h};
      double t=(K+val(z,nd,false,1-sg))/c;
      if(m<=l+1e-12&&t<l-1e-9)return false;
      if(t<=m){h=m;if(m<=l)break;m=max(l,t-.7);}
      else{h=min(h,t);if(t-m<=1.6)break;m=min(h,t-.7);}
      if(h-l<1e-9)break;}
    g=h;
    if(sg)r.l=max(r.l,-h);else r.h=min(r.h,h);
    return r.l<=r.h+1e-12;}
  bool shrink(Box&w,const double q[2][2])const{ // q[sg][node]
    for(int it=0;it<3;it++){Box o=w;for(int nd=0;nd<(inv?1:2);nd++)for(int s=0;s<2;s++)if(!cut(w,nd,s,q[s][nd]))return false;
      if(std::abs(o.y.l-w.y.l)+std::abs(o.y.h-w.y.h)+std::abs(o.x.l-w.x.l)+std::abs(o.x.h-w.x.h)<.1)break;}
    return true;}
  using K3=array<double,3>;
  static constexpr double eps=1e-3;
  // max signed inflow into face i while on its wall, walls moving linearly from a to n
  double wall(const Box&in,int s,int i,const K3&a,const K3&n)const{
    double q[2][2];for(int t=0;t<2;t++)for(int j=0;j<2;j++)q[t][j]=k0[t][j];
    for(int j=0;j<(inv?1:2);j++)q[s][j]=min(q[s][j],max(a[j],n[j]));
    auto df=[&](int p,int r){return max(a[p]-a[r],n[p]-n[r])+eps;};
    if(i<2)q[1-s][i]=min(q[1-s][i],-min(a[i],n[i])+eps);
    if(!inv){if(i<2)q[s][1-i]=min(q[s][1-i],df(2,i));else{q[1-s][0]=min(q[1-s][0],df(1,2));q[1-s][1]=min(q[1-s][1],df(0,2));}}
    face=i+3*s;Box w=in;if(!shrink(w,q))return -1e9;
    return val(w,i,true,s);}
  // advance ceilings k over dt; returns extreme signed y over closed slab
  double step(B a,B b,int s,K3&k,double dt)const{
    Box in{a,b,wire(),mid()};int m=inv?1:3;K3 st,n;bool drop[3]={};
    for(int i=0;i<3;i++){st[i]=k[i]+eps;n[i]=st[i];if(st[i]>=k0[s][i]){drop[i]=true;st[i]=n[i]=k0[s][i];}}
    K3 g;for(int i=0;i<3;i++)g[i]=k0[s][i];
    for(int pass=0;;pass++){if(pass>40)die("no step");
      bool ch=false;K3 nn=n;
      for(int i=0;i<m;i++){
        // a dropped face may come back: try it from the guard
        double f=wall(in,s,i,st,n),need=st[i]+dt*f;
        if(pass==0){nn[i]=f<-1e8?st[i]:min(need,g[i]);ch=true;} // wall out of reach: keep it where it is
        else if(need>n[i]+1e-9){nn[i]=min(g[i],need+.02+.05*std::abs(need-n[i]));if(nn[i]>n[i])ch=true;}}
      n=nn;if(!ch)break;}
    k=n;double q[2][2];for(int t=0;t<2;t++)for(int j=0;j<2;j++)q[t][j]=k0[t][j];
    for(int j=0;j<(inv?1:2);j++)q[s][j]=min(q[s][j],max(st[j],n[j]));
    if(!inv){} face=6;Box w=in;if(!shrink(w,q))die("empty");
    return s?w.y.l:w.y.h;}
  bool holds(B a,B b,int s,const K3&k)const{Box in{a,b,wire(),mid()};for(int i=0;i<(inv?1:3);i++)if(k[i]<k0[s][i]&&wall(in,s,i,k,k)>0)return false;return true;}
  K3 launch(B a,B b,B y,B x,int s)const{Box w{a,b,y,x};K3 k;k[0]=(s?-y.l:y.h)*C+val(w,0,false,s);k[1]=inv?0:(s?-x.l:x.h)*M+val(w,1,false,s);k[2]=k[0]+k[1];for(int i=0;i<3;i++)k[i]=min(k[i],k0[s][i]);return k;}
  // static guards for arbitrary inputs; weighted face w*Y+X on the + side
  bool guards(bool say)const{
    Box in{wire(),wire(),wire(),mid()};double W=8,KW=W*k0[0][0]+M*310;bool ok=true;double worst=-1e9;
    // launch strictly inside, voltages strictly inside
    B r{0,V.h};Box L{wire(),wire(),r,r};
    double slack=1e9;
    for(int s=0;s<2;s++){double y=(s?0:V.h)*C+val(L,0,false,s),x=inv?0:(s?0:V.h)*M+val(L,1,false,s);slack=min(slack,k0[s][0]-y);
      if(!inv){slack=min(slack,k0[s][1]-x);if(s)slack=min(slack,k0[1][2]-y-x);else slack=min(slack,(KW-W*y-x)/W);}}
    ok&=slack>0;
    Box g=in;double q[2][2]={{k0[0][0],k0[0][1]},{k0[1][0],k0[1][1]}};shrink(g,q);
    ok&=g.y.l>wire().l&&g.y.h<wire().h&&(inv||(g.x.l>mid().l&&g.x.h<mid().h));
    double st=30;
    for(int f=0;f<(inv?2:6);f++){int nd=f/2,s=f%2;
      for(double a=in.a.l;a<in.a.h;a+=st)for(double b=in.b.l;b<(inv?in.b.l+1:in.b.h);b+=st){
        double z[2][2]={{k0[0][0],k0[0][1]},{k0[1][0],k0[1][1]}};
        if(nd<2){z[1-s][nd]=-k0[s][nd]+eps;if(!inv){if(s)z[1][1-nd]=min(z[1][1-nd],k0[1][2]-k0[1][nd]+eps);else if(nd==0)z[0][1]=min(z[0][1],KW-W*k0[0][0]+eps);else z[0][0]=min(z[0][0],(KW-k0[0][1])/W+eps);}}
        else if(s){z[0][0]=min(z[0][0],k0[1][1]-k0[1][2]+eps);z[0][1]=min(z[0][1],k0[1][0]-k0[1][2]+eps);}
        else{z[1][0]=min(z[1][0],(k0[0][1]-KW)/W+eps);z[1][1]=min(z[1][1],W*k0[0][0]-KW+eps);}
        Box w{{a,min(a+st,in.a.h)},{b,min(b+st,in.b.h)},in.y,in.x};
        if(!shrink(w,z))continue;
        double r=val(w,nd,true,s)+(nd==2&&!s?(W-1)*val(w,0,true,s):0);
        if(r>worst){worst=r;if(getenv("DBG"))printf("  face %d%c a %g b %g y %.2f %.2f x %.2f %.2f in %.3f\n",nd,s?'-':'+',a,b,w.y.l,w.y.h,w.x.l,w.x.h,r);}if(r>0)ok=false;}}
    if(say)printf("guard inv %d C %g fan %d V %g-%g y [%.1f,%.1f] x [%.1f,%.1f] slack %.0f aC worst inflow %.4f uA %s\n",inv,C,fan,V.l,V.h,g.y.l,g.y.h,g.x.l,g.x.h,slack,worst,ok?"ok":"BROKEN");
    return ok;}
};
struct Gate{int y,a,b,fan;char op;};
struct Net{vector<Gate> g;vector<int> out;Net(const string&f){FILE*F=fopen(f.c_str(),"r");if(!F)die(f);char l[4096];int n;if(!fgets(l,4096,F))die("x");if(fscanf(F," gates %d",&n)!=1)die("gates");
  for(int i=0;i<n;i++){Gate h;if(fscanf(F,"%d %c %d %d %d",&h.y,&h.op,&h.a,&h.b,&h.fan)!=5)die("gate");g.push_back(h);}
  if(fscanf(F," outputs")==EOF)die("o");int y;while(fscanf(F,"%d",&y)==1)out.push_back(y);fclose(F);
  // recount fanout and order myself
  std::map<int,int> c;std::map<int,int> seen;for(int i=0;i<65;i++)seen[i]=1;for(auto&h:g){c[h.a]++;if(h.op!='I')c[h.b]++;if(!seen[h.a]||(h.op!='I'&&!seen[h.b])||seen[h.y])die("order");seen[h.y]=1;}
  for(auto&h:g)if(c[h.y]!=h.fan)die("fanout");if(out.size()!=33)die("33");}};
