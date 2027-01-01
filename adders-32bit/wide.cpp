// Secondary proof for the original temperature and supply intervals.
#ifndef WIDE
#error need the wide grid
#endif
#include "advance.hpp"
struct Result{int time,end;};
constexpr int low=85,high=100;
Result settle(Advance c,int a,int b){
    auto input=[&](int x){return x?Range{c.V.h-high,c.V.h+100}:Range{-100,low};};
    Box w{input(a),input(b),c.wire(),c.mid()};
    int s=!(a&&b),goal=s?high:low;
    int dt=c.C==240000?4:8;
    int start=c.C==240000?1800:7200;
    Q k=c.guard();
    vector<Q> q;
    vector<int> e;
    int ready=0;
    for(int t=0;t<3*start;t+=dt){
        q.push_back(k);
        auto y=c.run(w,k,dt*1000,s,s);
        int err=s?c.V.h-y.l:y.h;
        e.push_back(err);
        if(err>goal)ready=t+dt;
        if(t>=start){
            int n=q.size();
            for(int i=n-1;i>=max(n-100,0);i--){
                bool ok=true;
                for(int j=0;j<c.count();j++)ok&=k[j]<=q[i][j];
                if(ok){
                    int worst=*max_element(e.begin()+i,e.end());
                    return {worst>goal?100000:ready,worst};
                }
            }
        }
    }
    return {100000,2000};
}
int main(int argc,char **argv){
    require(argc==3,"wide grid mV");load(argv[1]);
    int v=stoi(argv[2]);
    require(970<=v&&v<=1025&&v%5==0,"V");
    int failures=0,logic=0,link=0;
    for(int L=0;L<=1;L++)for(int f=0;f<=3;f++)for(int inv=0;inv<=1;inv++){
        if(L?(inv||f%2==0):f>2)continue;
        Advance c(Cell{{v,v+5},bool(inv)});c.fan=f;c.C=L?960000:240000;
        if(!c.invariant()){
            cout<<"guard "<<v<<" "<<L<<" "<<f<<" "<<inv<<endl;
            c.invariant(true);failures++;
        }
        for(int a:{0,1})for(int b=inv?2:0;b<(inv?3:2);b++){
            auto r=settle(c,a,b);
            auto &t=L?link:logic;t=max(t,r.time);
            if(r.time==100000){
                cout<<"tail "<<v<<" "<<L<<" "<<f<<" "<<a<<b<<" "<<r.end<<endl;
                failures++;
            }
        }
    }
    cout<<"band "<<v<<" "<<v+5<<" logic "<<logic<<" link "<<link<<" failures "<<failures<<endl;
    return failures>0||logic>2400||link>9000;
}
