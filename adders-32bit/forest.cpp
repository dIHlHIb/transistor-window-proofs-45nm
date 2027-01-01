// Stronger prefix bound. Tabulate both output polarities separately
// for each distinct pair of incoming profiles and actual fanout.
#include "advance.hpp"
#include <map>
#include <tuple>
using Wave = vector<int>;
using Pair = array<Wave,2>;
constexpr Range supply{970,975};
constexpr int top=1075;
int dt,steps=0,loops=0;
int readAt(const Wave &v,int t){return v.at(min(t,int(v.size())-1));}
Range port(int s,int e){
    require(e>=0&&e<=top,"error range");
    return s?Range{975-e,1075}:Range{-100,e};
}
bool dominates(const Q &a,const Q &b){
    for(int i=0;i<6;i++)if(a[i]<b[i])return false;
    return true;
}
void joinWave(Wave &v,const Wave &w){
    if(v.empty()){v=w;return;}
    v.resize(max(v.size(),w.size()),v.back());
    for(int j=0;j<int(v.size());j++)v[j]=max(v[j],readAt(w,j));
}
Wave sweep(Advance c,const Wave &A,int a,const Wave &B,int b){
    Q k=c.guard();
    vector<Q> history;
    int s=!(a&&b),end=int(max(A.size(),B.size()))-1;
    Wave out;
    // Before the first useful input constraint we only use the
    // already certified charge guards and maximal voltage error.
    for(int j=0;j<=end+6000/dt;j++){
        int x=readAt(A,j),z=c.inv?0:readAt(B,j);
        if(j<end&&out.empty()&&min(x,c.inv?top:z)>800)continue;
        if(out.empty())out.resize(j,top);
        Box w{port(a,x),port(b,z),c.wire(),c.mid()};
        if(j>=end)history.push_back(k);
        auto r=c.run(w,k,dt*1000,s,s);steps++;
        out.push_back(clamp(s?975-r.l:r.h,0,top));
        if(j>=end+1100/dt){
            int n=int(history.size());
            for(int i=n-1;i>=max(0,n-100);i--)if(dominates(history[i],k)){
                int tail=*max_element(out.begin()+end+i,out.end());
                out.back()=tail;
                for(int t=j-1;t>=0;t--)out[t]=max(out[t],out[t+1]);
                while(out.size()>1&&out[out.size()-2]==out.back())out.pop_back();
                loops++;
                return out;
            }
        }
    }
    throw runtime_error("no tail");
}
Pair solve(const Pair &A,const Pair &B,int fan,bool inv){
    require(0<=fan&&fan<=2,"fanout");
    Advance c(Cell{supply,inv});c.fan=fan;
    Pair out;
    for(int a:{0,1})for(int b=inv?1:0;b<=1;b++){
        Wave w=sweep(c,A[a],a,inv?A[a]:B[b],b);
        joinWave(out[!(a&&b)],w);
    }
    return out;
}
int ready(const Wave &v,int m){
    auto it=find_if(v.begin(),v.end(),[&](int e){return e<=m;});
    if(it==v.end())cerr<<"steady "<<v.back()<<" goal "<<m<<endl;
    require(it!=v.end(),"steady error");
    return (it-v.begin())*dt;
}
int main(int argc,char **argv){
    require(argc==3,"forest grid dt");
    dt=stoi(argv[2]);require(dt==4||dt==8,"tick");
    load(argv[1]);
    // All primaries, both polarities. Old inputs that do not switch
    // and the tied ground are also inside the respective envelopes.
    vector<Pair> waves(1);
    for(int t=0;t<=8000;t+=dt){
        waves[0][0].push_back(975-t*975/8000);
        waves[0][1].push_back(975-t*970/8000);
    }
    map<tuple<int,int,int>,int> memo;
    map<int,int> id;
    for(int i=0;i<=64;i++)id[i]=0;
    ifstream net("tree.net");
    string line,key;int n;
    getline(net,line);net>>key>>n;require(key=="gates"&&n==694,"tree");
    for(int j=0;j<n;j++){
        int a,b,y,f;char op;
        require(bool(net>>y>>op>>a>>b>>f)&&!id.count(y)&&y>64,"gate");
        bool inv=op=='I';
        require(inv?b==-1:op=='N',"op");
        int l=id.at(a),r=inv?-1:id.at(b);
        auto k=make_tuple(l,r,f);
        if(!memo.count(k)){
            auto v=solve(waves[l],waves[inv?l:r],f,inv);
            memo[k]=int(waves.size());
            waves.push_back(std::move(v));
        }
        id[y]=memo.at(k);
    }
    net>>key;require(key=="outputs","outputs");
    int T=0;
    for(int j=0;j<33;j++){
        int y;require(bool(net>>y),"pin");
        cout<<"output "<<j<<" wire "<<y;
        for(int s:{0,1}){
            auto &v=waves[id.at(y)][s];
            int t=ready(v,60);
            cout<<" "<<s<<" mid "<<ready(v,485)<<" stable "<<t<<" tail "<<v.back();
            T=max(T,t);
        }
        cout<<endl;
    }
    cout<<"dt "<<dt<<" profile pairs "<<waves.size()<<" steps "<<steps<<" cycles "<<loops<<" stop "<<T<<endl;
}
