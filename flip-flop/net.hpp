#include <bounds.hpp>
#include "oracle.hpp"
#include <unordered_map>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
#include <cmath>
using namespace std;
using A=array<int,24>;
using Bx=array<int,12>;
int bit=0,T=85,V=970,step=500,en,dtc;
bool fixedD;
int ori[]={0,1,0,1,0,1};
const char* label="XMKYQB";
constexpr int w=6,E=1<<28;
constexpr int C=6,N=7,D=8,Rail=9;
struct S{int d,g,s,n,p;};
vector<S> dev{{0,N,D,1,2},{1,0,Rail,2,3},{2,1,Rail,1,2},{0,C,2,1,1},{3,C,1,1,1},{4,3,Rail,1,2},{5,4,Rail,1,1},{3,N,5,1,1}};
int opp(int i){return i<6?i+6:i-6;}
struct Stamp{int d,g,s,p,j,m,other;};
vector<Stamp> net[6];
struct Pair{int i,j;};
Pair pairs[]={{0,2},{6,8},{1,3},{7,9},{3,5},{9,11}};
constexpr int QMAX=18;
int gateparts=1;

unordered_map<unsigned long long,array<int,7>> tab;
int off[6]={0,0,0,0,0,0},cm[6]={1500,1500,1500,1500,2500,1500},cmx[6]={1700,1700,1700,1700,3500,1700},cp[6]={2500,2500,1300,2000,1500,1000};
int highV=970;
int eps=0,eqp=0;

int calls=0;
vector<Finger<double>> models;
int point(int d,int g,int s,int p,int j,int t){
 
 unsigned long long key=(((d+2048LL)*4096+(g+2048))*4096+s+2048)*4+p+2*t;
 if(tab.size()>1200000)tab.clear();auto f=tab.find(key);
 if(f!=tab.end())return f->second[j];
 auto z=models[p+2*t].eval(d*.001,g*.001,s*.001,d<s);
 array<int,7> arr;
 for(int a=0;a<3;a++){
   arr[a]=int(round(-z.i[a]*1e6));
   arr[a+4]=int(round(z.q[a]*1e6));
 }
 arr[3]=arr[0]+arr[2];
 tab.emplace(key,arr);
 return arr[j];
}
struct Box{
 Bx g;
 pair<int,int> pin(int i,int p){
    if(i<6){
        if(ori[i]==p)return {-g[opp(i)],g[i]};
        return {V-g[i],highV+g[opp(i)]};
    }
    if(i==Rail)return {0,0};
    if(i==D)return !fixedD?make_pair(0,highV):bit==p?make_pair(0,0):make_pair(V,highV);
    return ((i==C)!=p)?make_pair(V*en/12000,(highV*(en+dtc)+11999)/12000):
      make_pair(V*(12000-en-dtc)/12000,(highV*(12000-en)+11999)/12000);
 }
 int sum(int i,bool q,int skip=-1,int joined=-1){
    int r=0,a=i%6;
    for(auto &o:net[a])if(o.other!=skip){
        int p=o.p,j=o.other==joined?3:o.j;
        int sg=((i>=6)^(p!=ori[a]))?-1:1;
        auto [d,u]=pin(o.d,p);auto [b,e]=pin(o.g,p);auto [s,v]=pin(o.s,p);
        Request rk{TL,TH,p,j,sg,int(q),d,u,b-25,e+25,s,v};
        if(saving)requests.push_back(rk);
        auto it=known.find(rk);
        if(it!=known.end()){r+=o.m*it->second[0];continue;}
        int val=-E;
        for(int t=0;t<=(TL!=TH);t++)
        for(int x:{d,u})for(int z:{s,v})for(int a:{-25,25}){
            int y=a+(a>0?e:b);
            int shift=q?a*(j==1?112:-56):0;
            val=max(val,sg*(point(x,y,z,p,j+(q?4:0),t)-shift));

        }
        int gap=q?(j==1?eqp+350:eqp):(j==1||j==3)?25:max(eps,abs(val)/68);
        if(q&&j!=1&&o.s!=Rail&&e>400){
            if(sg>0&&(j==0?u:v)<400 && (j==0?v-s:u-d)>100)gap=max(gap,6400);
            else gap=max(gap,1900);
        }
        val+=gap; if(saving)known[rk]={val,0,0,0};
        r+=o.m*val;
    }
    return r;
 }
 int charge(int i,int x){
    // signed q <= at x or below
    ++calls;
    int a=i%6;
    int y=g[i];g[i]=x;int d=sum(i,true)+(i<6?off[a]:-off[a]);g[i]=y;
    int64_t r=d-cp[a]*x;
    return (cm[a]+cp[a])*x+ceiling((cm[a]+cp[a])*r,(r>0?cm[a]:cmx[a])+cp[a]);
 }
 int upper(int i,int z){
    int h=g[i],l=-g[opp(i)];
    if(-charge(opp(i),-h)<=z)return h;
    // first x with lower bound >z, minus zero
    int slope=cm[i%6]+cp[i%6];
    for(int h0=h,r=0;r<3 && l<h;r++){
       int q=-charge(opp(i),-h);
       int m=max(l,h-(q-z)/slope-1);
       if(-charge(opp(i),-m)>z)h=m;
       else {l=m+1;break;}
    }
    for(int j=0;j<10 && l+1<h;j++){
       int m=l+(h-l)/2;
       if(-charge(opp(i),-m)>z)h=m;
       else l=m+1;
    }
    return h;
 }
 int rate(int i){
    auto adjusted=[&](int a,int r){
       int j=a%6;
       return max(r,ceiling(int64_t(r)*(cm[j]+cp[j]),cmx[j]+cp[j]));
    };
    if(i<12)return adjusted(i,sum(i,false));
    auto [a,b]=pairs[i-12];
    int rs=sum(a,false,-1,b%6)+sum(b,false,a%6);
    int u=sum(a,false),v=sum(b,false);
    return max({adjusted(a,rs),adjusted(b,rs),adjusted(a,rs-v)+v,adjusted(b,rs-u)+u});
 }
};

int level=2;

// Gate and charge projections are recorded so replay needs no searching.
int one(Box x,A k,int i,int z,int target,Branch* plan){
    int a=i<12?i:pairs[i-12].i,b=i<12?-1:pairs[i-12].j;
    if(i<12)k[opp(a)]=min(k[opp(a)],-z);
    else {
      k[opp(a)]=min(k[opp(a)],k[b]-z);
      k[opp(b)]=min(k[opp(b)],k[a]-z);
    }
    for(int t=12;t<QMAX;t++){
        auto [u,v]=pairs[t-12];
        k[u]=min(k[u],k[t]+k[opp(v)]);
        k[v]=min(k[v],k[t]+k[opp(u)]);
    }
    for(int j=0;j<6;j++)if(k[j]+k[j+6]<0){
        if(plan)plan->put(-2);
        return -E;
    }
    auto reduce=[&](int j){
        int h=x.upper(j,k[j]);
        if(h>=x.g[j])return false;
        if(plan){
            int val=save(*plan,[&]{return x.charge(opp(j),-h);});
            if(val>=-k[j])return false;
            plan->put(j);plan->put(h);
        }
        x.g[j]=h;
        return true;
    };
    auto test=[&](){
        if(plan){
            plan->put(-1);
            return save(*plan,[&]{return x.rate(i);});
        }
        return x.rate(i);
    };
    if(plan && x.rate(i)<=target)return test();
    for(int r=0;r<level;r++){
        reduce(opp(a));
        if(b>=0)reduce(opp(b));
        if(plan&&x.rate(i)<=target)return test();
        for(int j=0;j<6;j++){
            int side=j+(a>=6?6:0);
            if(j==a%6 || (b>=0&&j==b%6))continue;
            bool interacts=false;
            for(auto &d:net[a%6])if(d.other==j)interacts=true;
            if(b>=0)for(auto &d:net[b%6])if(d.other==j)interacts=true;
            if(interacts&&reduce(side)&&plan&&x.rate(i)<=target)return test();
        }
    }
    for(int j:{a,opp(a)})if(x.charge(j,x.g[j]) < -k[opp(j)]){
        if(plan){
            plan->put(-3);plan->put(j);
            require(save(*plan,[&]{return x.charge(j,x.g[j]);}) < -k[opp(j)]);
        }
        return -E;
    }
    return test();
}
int check(Box x,A k,int i,int z,int target,Branch* plan){
    int a=i<12?i:pairs[i-12].i;
    int r=one(x,k,i,z,target,nullptr);
    int gate=-1,parts=gateparts>=10&&step!=38000?gateparts-5:gateparts;
    if((i==16||i==17||i==3||i==9)&&en<12000)gate=4;
    else if((a%6==5||a%6==4||a%6==1||a%6==2)&&x.g[a]>(a>=6?0:V)+10)gate=a%6-1;
    if(r<=target||gate<0||parts<2||x.g[gate]+x.g[gate+6]<80){
        if(!plan)return r;
        plan->put(-1);
        return one(x,k,i,z,target,plan);
    }
    int l=-x.g[gate+6],h=x.g[gate];
    int v=-E;
    if(plan){plan->put(gate);plan->put(parts);}
    for(int j=0;j<parts;j++){
       Box y=x;
       y.g[gate+6]=-l-(h-l)*j/parts;
       y.g[gate]=l+(h-l)*(j+1)/parts;
       v=max(v,one(y,k,i,z,target,plan));
       if(!plan&&v>=r)return r;
    }
    return v;
}
void init(){
 models.clear();for(int t:{TL,TH})for(int p:{0,1})models.emplace_back(p,double(t));
 for(int j=0;j<6;j++){net[j].clear();ori[j]=(j==1||j==3||j==5);}
 tab.clear();known.clear();requests.clear();saving=false;en=dtc=0;fixedD=false;
 boxes=failures=repairs=calls=0;
 for(int j=0;j<6;j++)ori[j]^=bit;
 for(auto o:dev)for(int p:{0,1}){
    int g=o.g<6||!p?o.g:13-o.g;
    int u[]={o.d,g,o.s};
    for(int j=0;j<3;j++)if(u[j]<6)net[u[j]].push_back({o.d,g,o.s,p,j,p?o.p:o.n,u[1]<6?u[1-j]:u[2-j]});
 }
 Box x{};for(int i=0;i<6;i++)x.g[i]=x.g[i+6]=0;
 for(int i=0;i<6;i++)off[i]=-x.sum(i,true);
}
