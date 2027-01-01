// upper|lower  ripple|tree  card net dt out
// upper: for every wire and each FINAL bit an envelope that holds for every operand pair (assignments of a gate's
//   final inputs are taken independently, so all 2^128 pairs and more are inside); prehistory = anything inside the guards.
// lower: one named launch, enclosure of both sides at fixed offsets.
#include "core.hpp"
#include <chrono>
#include <map>
using W=vector<double>;
static double now(){return clock()/double(CLOCKS_PER_SEC);}
int main(int c,char**v){
  if(c<7)die("args");string mode=v[1],name=v[2];Net net(v[4]);double dt=atof(v[5]);bool up=mode=="upper";
  B V=up?B{970,975}:B{970,970};bool wide=getenv("WIDE");if(wide)V={atof(getenv("WIDE")),atof(getenv("WIDE"))+5};Dev D(v[3],wide?vector<double>{0,28,57,85}:up?vector<double>{80,82.5,85}:vector<double>{85});
  const double lim=getenv("WIDE")?100:60,GH=V.h+100,GL=-100;long steps=0;std::map<int,array<int,1>> dummy;
  auto at=[](const W&w,int j)->double{return w[min<size_t>(j,w.size()-1)];};
  std::map<std::array<double,4>,std::unique_ptr<Cell>> cells;
  auto cell=[&](Gate&h,double bias)->Cell&{double C=h.op=='L'?960:240;std::array<double,4> k{double(h.op=='I'),C,double(h.fan),bias};auto&p=cells[k];
    if(!p){B sh=up?B{-25,25}:B{bias,bias};p.reset(new Cell(&D,h.op=='I',C,h.fan,V,sh));Cell g(&D,h.op=='I',C,h.fan,V,{-25,25});if(!g.guards(false))die("guard");}return *p;};
  if(up){
    // env[w][0]=upper voltage bound if final 0; env[w][1]=lower bound if final 1 ; per closed slab [j dt,(j+1)dt]
    vector<array<W,2>> E(1);for(double t=0;t<8000;t+=dt){E[0][0].push_back(V.h-V.h*t/8000);E[0][1].push_back(V.l*t/8000);}E[0][0].push_back(0);E[0][1].push_back(V.l);
    std::map<int,int> id;for(int i=0;i<65;i++)id[i]=0;std::map<std::array<int,4>,int> memo;
    auto box=[&](const W&w,int f,int j)->B{double e=at(w,j);return f?B{max(GL,e),GH}:B{GL,min(GH,e)};};
    for(auto&h:net.g){bool inv=h.op=='I';std::array<int,4> key{id[h.a],inv?-1:id[h.b],h.fan,h.op};if(memo.count(key)){id[h.y]=memo[key];continue;}
      Cell&x=cell(h,0);auto&A=E[id[h.a]];auto&Bb=E[inv?id[h.a]:id[h.b]];array<W,2> out;
      for(int fa=0;fa<2;fa++)for(int fb=inv?1:0;fb<2;fb++){
        int f=!(fa&&fb),s=f; // final 1 -> lower bound, sign 1
        const W&wa=A[fa],&wb=inv?wa:Bb[fb];size_t end=max(wa.size(),wb.size());W r;Cell::K3 k{x.k0[s][0],x.k0[s][1],x.k0[s][2]};
        auto inf=[&](const W&w,int g,int j){double e=at(w,j);return g?e>150:e<850;};bool on=false;
        for(int j=0;;j++){
          if(!on){on=f?(fa==0&&inf(wa,0,j))||(!inv&&fb==0&&inf(wb,0,j)):inf(wa,1,j)&&(inv||inf(wb,1,j));if(!on){if(size_t(j)>end+10)die("never");r.push_back(f?GL:GH);continue;}}
          B a=box(wa,fa,j),b=inv?B{0,0}:box(wb,fb,j);double y=x.step(a,b,s,k,dt);steps++;r.push_back(y);
          if(size_t(j)>=end||(j%8==0&&(f?V.h-y<lim-8:y<lim-8))){Cell::K3 z=k;for(int i=0;i<3;i++)z[i]=min(z[i]+20,x.k0[s][i]);
            if((f?V.h-y<lim-1:y<lim-1)&&x.holds(a,b,s,z)){Cell::K3 q=z;double t=x.step(a,b,s,q,dt);r.push_back(t);break;}
            if(size_t(j)>end+12000/dt)die("no tail wire "+std::to_string(h.y)+" final "+std::to_string(f)+" y "+std::to_string(y)+" pins "+std::to_string(fa)+std::to_string(fb)+" k "+std::to_string(k[0])+" "+std::to_string(k[1])+" "+std::to_string(k[2]));}
        }
        for(int j=int(r.size())-2;j>=0;j--)r[j]=f?min(r[j],r[j+1]):max(r[j],r[j+1]);
        W&o=out[f];if(o.empty())o=r;else{size_t n=max(o.size(),r.size());W q(n);for(size_t j=0;j<n;j++)q[j]=f?min(at(o,j),at(r,j)):max(at(o,j),at(r,j));o=q;}
      }
      if(getenv("DBG")){fprintf(stderr,"%d %c steps %ld len %zu %zu cpu %.1f\n",h.y,h.op,steps,out[0].size(),out[1].size(),now());}
      memo[key]=E.size();id[h.y]=E.size();E.push_back(out);
    }
    double T=0,T37=0;int w=-1;for(size_t i=0;i<net.out.size();i++){auto&e=E[id[net.out[i]]];double a=0;
      for(int f=0;f<2;f++)for(size_t j=0;j<e[f].size();j++){double z=f?V.h-e[f][j]:e[f][j];if(z>lim)a=max(a,(j+1)*dt);bool bad=f?e[f][j]<.7*V.h:e[f][j]>.3*V.l;if(bad)T37=max(T37,(j+1)*dt);}
      if(i%8==7||i==32)printf("output %zu wire %d settled(60/915 mV) %g\n",i,net.out[i],a);if(a>T)T=a,w=i;}
    printf("UPPER %s dt %g : all outputs within %g mV of the rails from %g ps (output %d), inside 30/70%% from %g ps. profiles %zu steps %ld cpu %.1f\n",name.c_str(),dt,lim,T,w,T37,E.size(),steps,now());
    FILE*F=fopen(v[6],"wb");int m=id.size();fwrite(&m,4,1,F);fwrite(&dt,8,1,F);for(auto&p:id){fwrite(&p.first,4,1,F);for(int f=0;f<2;f++){int n=E[p.second][f].size();fwrite(&n,4,1,F);vector<float> z(E[p.second][f].begin(),E[p.second][f].end());fwrite(z.data(),4,n,F);}}fclose(F);
  }else{
    double H=c>7?atof(v[7]):16000;int N=H/dt;const double v0=970;
    struct Wv{int o,f;W lo,hi;};vector<Wv> E;auto con=[&](int b){Wv w{b,b,{b*v0},{b*v0}};return w;};
    E.push_back(con(0));E.push_back(con(1));{Wv w{0,1,{},{}};for(int j=0;j<N;j++){w.lo.push_back(min(v0,j*dt*v0/8000));w.hi.push_back(min(v0,(j+1)*dt*v0/8000));}E.push_back(w);}
    std::map<int,int> id;id[64]=0;for(int i=0;i<32;i++){id[2*i]=i?1:2;id[2*i+1]=i?0:2;}
    int msb=getenv("MSB")?atoi(getenv("MSB")):0; // 1 both most significant bits rise, 2 only A31, 3 only B31; low bits zero, no gate shifts
    if(msb){for(int i=0;i<62;i++)id[i]=0;id[62]=msb==3?1:2;id[63]=msb==2?1:2;}
    int target=name=="ripple"?448:net.out[31];
    std::map<int,int> need;need[target]=1;for(int i=net.g.size()-1;i>=0;i--){auto&h=net.g[i];if(need[h.y]){need[h.a]=1;if(h.op!='I')need[h.b]=1;}}
    std::map<std::array<double,5>,int> memo;
    for(auto&h:net.g)if(need[h.y]){bool inv=h.op=='I';auto&A=E[id[h.a]];auto&Q=E[inv?1:id[h.b]];int o=!(A.o&&Q.o),f=!(A.f&&Q.f);double bias=0;
      if(msb){}else if(name=="tree")bias=o==f?0:o?-25:25;
      else{int slot=(h.y-64)%12;if(h.y==68||(slot==11&&h.y!=75))bias=-25;if(slot==0)bias=25;}
      std::array<double,5> key{double(id[h.a]),inv?-1.:id[h.b],double(h.fan),double(h.op),bias};if(memo.count(key)){id[h.y]=memo[key];continue;}
      Cell&x=cell(h,bias);Wv w{o,f,{},{}};double y0=o*v0,x0=(A.o&&!Q.o)?v0:0;B a0{A.o*v0,A.o*v0},b0{Q.o*v0,Q.o*v0};
      for(int s=0;s<2;s++){auto k=x.launch(a0,b0,{y0,y0},{x0,x0},s);W&r=s?w.lo:w.hi;
        bool lateSide=o!=f&&s==o?false:true;bool skip=!msb&&name=="ripple"&&o!=f&&(o?s==0:s==1); // ripple: only the early (departure) side matters
        if(skip){r.push_back(s?GL:GH);continue;}(void)lateSide;
        B pa{1e9,0},pb{1e9,0};bool still=false;double y=0;
        for(int j=0;j<N;j++){B a{at(A.lo,j),at(A.hi,j)},b=inv?B{0,0}:B{at(Q.lo,j),at(Q.hi,j)};
          bool same=a.l==pa.l&&a.h==pa.h&&b.l==pb.l&&b.h==pb.h;
          if(same&&still){r.push_back(y);continue;}
          auto k1=k;y=x.step(a,b,s,k,dt);steps++;still=true;for(int i=0;i<(inv?1:3);i++)if(k[i]>k1[i]+2*x.eps)still=false;
          if(same&&j%4==0){auto z=k;for(int i=0;i<3;i++)z[i]=min(z[i]+20,x.k0[s][i]);still=x.holds(a,b,s,z);if(still){k=z;auto q=k;y=x.step(a,b,s,q,dt);}}else still=false;
          pa=a;pb=b;r.push_back(y);
          if(!msb&&name=="ripple"&&o!=f&&(s?y<20:y>v0-20)){r.push_back(s?GL:GH);break;}
        }}
      if(o!=f&&(name=="ripple"?(h.y-64)%60==0||h.y>440:h.y==target)){const W&r=o?w.lo:w.hi;auto cr=[&](double z){size_t j=0;while(j<r.size()&&(o?r[j]>z:r[j]<z))j++;return j*dt;};printf("wire %d %d->%d cannot cross half before %g, final spec not before %g\n",h.y,o,f,cr(v0/2),cr(o?.3*v0:.7*v0));}
      if(msb&&o!=f&&(h.y==440||h.y==448)){double L=0,U=0;const W&e=o?w.lo:w.hi,&l=o?w.hi:w.lo;for(size_t j=0;j<e.size();j++){double p=o?v0-e[j]:e[j],q=o?v0-l[j]:l[j];if(p>=v0/2&&!L)L=j*dt;if(q>=v0/2&&!U)U=(j+1)*dt;}printf("case %d wire %d half supply in [%g,%g]\n",msb,h.y,L,U);}
      memo[key]=E.size();id[h.y]=E.size();E.push_back(w);
    }
    printf("LOWER %s dt %g profiles %zu steps %ld cpu %.1f\n",name.c_str(),dt,E.size(),steps,now());
  }
}
