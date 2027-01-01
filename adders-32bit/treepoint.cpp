// Integrate the actual ancestor cone for sum 31 in the prefix circuit.
// Every direction uses both signs of the charge walls. Terminal bounds
// for gates outside the cone are supplied by the simultaneous guards.
#include "advance.hpp"
#include <map>
#include <tuple>
#include <set>
int dt,steps=0;
constexpr int V=970,H=16000;
struct Wire{
    int old,final;
    vector<Range> bounds;
    Range init()const{return {old*V,old*V};}
    Range at(int t)const{return bounds.at(t);}
    int first(int x)const{
        int j=0;
        while(j<int(bounds.size())&&(old?V-at(j).l:at(j).h)<x)j++;
        return dt*j;
    }
};
Wire primary(int old,int now){
    Wire w{old,now};
    int a=old*V;
    for(int t=0;t<H;t+=dt){
        if(old==now)w.bounds.push_back({a,a});
        else w.bounds.push_back({min(V,t*V/8000),min(V,((t+dt)*V+7999)/8000)});
    }
    return w;
}
Wire solve(const Wire&A,const Wire&B,int fan,bool inv){
    Wire out{!(A.old&&B.old),!(A.final&&B.final)};
    Advance c(Cell{{V,V},inv});c.fan=fan;c.shift=0;
    c.bias=out.old==out.final?0:out.old?-25:25;
    require(0<=fan&&fan<=2,"fanout");
    int m=A.old&&!B.old?V:0;
    Q k=c.initial({A.init(),B.init(),out.init(),{m,m}});
    for(int j=0;j<H/dt;j++){
        Box w{A.at(j),B.at(j),c.wire(),c.mid()};
        auto r=c.run(w,k,dt*1000);steps++;
        out.bounds.push_back(r);
    }
    return out;
}
struct Gate{int y,a,b,f;char op;};
int main(int argc,char**argv){
    require(argc==3,"treepoint grid dt");
    dt=stoi(argv[2]);require(dt==4||dt==8||dt==2,"dt");
    load(argv[1]);
    ifstream net("tree.net");
    string line,key;int n;
    getline(net,line);net>>key>>n;require(key=="gates"&&n==694,"tree");
    vector<Gate> g(n);
    for(auto &h:g)require(bool(net>>h.y>>h.op>>h.a>>h.b>>h.f),"gate");
    int target;net>>key;require(key=="outputs","outputs");
    for(int j=0;j<32;j++)require(bool(net>>target),"pin");
    require(target==1000+14*31+11,"sum 31");
    set<int> need{target};
    for(int j=n-1;j>=0;j--){
        auto h=g[j];
        if(!need.count(h.y))continue;
        need.insert(h.a);
        if(h.op!='I')need.insert(h.b);
    }
    map<int,int> id;
    vector<Wire> waves{primary(0,0),primary(1,1),primary(0,1)};
    for(int i=1;i<32;i++){id[2*i]=1;id[2*i+1]=0;}
    id[0]=id[1]=2;id[64]=0;
    map<tuple<int,int,int>,int> memo;
    int gates=0;
    for(auto h:g)if(need.count(h.y)){
        bool inv=h.op=='I';
        require(inv?h.b==-1:h.op=='N',"op");
        int l=id.at(h.a),r=inv?-1:id.at(h.b);
        auto k=make_tuple(l,r,h.f);
        if(!memo.count(k)){
            auto w=solve(waves[l],waves[inv?1:r],h.f,inv);
            memo[k]=int(waves.size());
            waves.push_back(std::move(w));
        }
        id[h.y]=memo.at(k);gates++;
        auto &w=waves[id[h.y]];
        if(w.old!=w.final)cout<<h.y<<" "<<w.old<<w.final<<" mid "<<w.first(485)<<" end "<<w.first(679)<<endl;
    }
    auto &w=waves[id.at(target)];
    require(w.old==1&&!w.final,"bit");
    int t=w.first(679);
    require(t>=dt,"lower");
    cout<<"dt "<<dt<<" gates "<<gates<<" profiles "<<waves.size()<<" steps "<<steps
        <<" sum31 above 30% through "<<t<<" ps "<<w.at(t/dt-1)<<endl;
}
