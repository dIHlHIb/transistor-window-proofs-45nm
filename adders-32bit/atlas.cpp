// Produce the trusted scratch table anew, never read bounds from certificates.
#include <pair.hpp>
#include "grid.hpp"
#include <chrono>
using namespace chrono;
using Box=array<R,4>;
long long calls=0,bad=0;
vector<Finger<R>> bank[2];
void enclose(Limits &out,Box b,int p,bool rev,int index,int depth=0){
    R &a=b[rev?0:2],&h=b[rev?2:0];
    if(a.a>h.b)return;
    a.b=min(a.b,h.b);h.a=max(h.a,a.a);
    try{
        calls++;
        // In addition to the actual terminals return an interval with
        // transport cancelled exactly. The generated code adds a 4th current.
        auto z=index<0?Finger<R>(p,b[3]).eval(b[0],b[1],b[2],rev):
                       bank[p][index].eval(b[0],b[1],b[2],rev);
        for(int j=0;j<7;j++){
            R w=(j<3?z.q[j]:-z.i[j-3])*1000000;
            if(!(w.a>-900000000&&w.b<900000000))throw Split{};
            out.v[2*j]=max(out.v[2*j],int(ceil(w.b)));
            out.v[2*j+1]=max(out.v[2*j+1],int(ceil(-w.a)));
        }
    }catch(Split const&){
        if(depth>=9){out.fail();return;}
        int axis=0;double score=0;
        for(int i=0;i<4;i++){
            double d=(hi(b[i])-lo(b[i]))*(i==3?.001:1.);
            if(d>score)axis=i,score=d;
        }
        double m=(b[axis].a+b[axis].b)*.5;
        Box r=b;b[axis].b=r[axis].a=m;
        if(axis==3)index=-1;
        enclose(out,b,p,rev,index,depth+1);
        enclose(out,r,p,rev,index,depth+1);
    }
}
int main(int argc,char**argv){
    if(argc!=3)return 2;
    int low=0,high=85;
    if(string(argv[2])=="warm")low=80;
    else if(string(argv[2])=="point")low=85;
    else if(string(argv[2])!="all")return 2;
    environment();
    FILE *fp=fopen(argv[1],"wb");
    if(!fp)return 2;
    auto start=steady_clock::now();
    for(int k=0;k<3;k++){
        Geometry g(k);int p=k==1;
        bank[p].clear();
        int N=low>=80?1:(k==2?6:10);
        auto temp=[&](int i){return R(low+(high-low)*double(i)/N,low+(high-low)*double(i+1)/N);};
        for(int i=0;i<N;i++)bank[p].emplace_back(p,temp(i));
        auto volts=[](const Grid& z,int i){return z.n()==1?R(0):R(z.edge[i],z.edge[i+1])/1000;};
        for(int d=0;d<g.D.n();d++){
          for(int j=0;j<g.G.n();j++)for(int s=0;s<g.S.n();s++){
            Limits u;u.empty();
            for(int i=0;i<N;i++){
                Box b{volts(g.D,d),volts(g.G,j),volts(g.S,s),temp(i)};
                enclose(u,b,p,false,i);
                enclose(u,b,p,true,i);
            }
            if(abs(u.v[0])>=1000000000)bad++;
            if(fwrite(&u,sizeof u,1,fp)!=1)return 3;
          }
          if((d+1)%20==0||d+1==g.D.n()){
              printf("grid %d %d/%d %lld evals %lld invalid %.3f cpu %.3f wall\n",k,d+1,g.D.n(),calls,bad,double(clock())/CLOCKS_PER_SEC,duration<double>(steady_clock::now()-start).count());fflush(stdout);
          }
        }
    }
    int status=fclose(fp)!=0;fflush(stdout);return status||bad!=0;
}
