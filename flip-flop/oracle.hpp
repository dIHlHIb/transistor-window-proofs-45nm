// A candidate limit is sufficient only if the separate interval routine passes.
// All choices made without a receipt are heuristics.
#include <array>
#include <unordered_map>
#include <vector>
#include <map>
#include <cstdio>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <ctime>
#include <filesystem>
using namespace std;
extern "C" int certify(const int*,int,int,int*);
using Request=array<int,12>;
using Record=array<int,4>;
using Log=vector<Request>;
using Code=vector<int>;
int TL=85,TH=85;
int ceiling(int64_t a,int64_t b){return int(a/b+(a%b>0));}
void require(bool b){if(!b)throw runtime_error("check");}
struct Hash{
    size_t operator()(Request const& a)const{
        size_t r=0;
        for(auto t:a)r=r*19260817u+unsigned(t);
        return r^(r>>32);
    }
};
unordered_map<Request,Record,Hash> known;
Log requests;
bool saving=false,trial=false;
long long boxes,failures;
int repairs=0;
struct Branch{
    Code code;
    Log uses;
    void put(int j){code.push_back(j);}
    void follow(Branch const& b){
        code.insert(code.end(),b.code.begin(),b.code.end());
        uses.insert(uses.end(),b.uses.begin(),b.uses.end());
    }
};
template<typename F>int save(Branch& b,F f){
    saving=true;
    int n=f();
    saving=false;
    b.uses.insert(b.uses.end(),requests.begin(),requests.end());
    requests.clear();
    return n;
}
bool verify(const Log& log){
    bool ok=true;
    if(trial)return true;
    for(auto &k:log){
        auto &u=known.at(k);
        if(u[1]!=0)continue;
        int start=u[0],delta=k[5]?1000:k[3]==1?10:200;
        for(int i=0;;i++){
            if(i>13)throw runtime_error("domain");
            int buf[3]={};
            int s=certify(k.data(),u[0],i<3?850:3000,buf);
            require(s>=0);
            boxes+=buf[0];
            if(s==1){
                require(buf[1] && buf[2]<=u[0]);
                u={u[0],buf[0],buf[1],buf[2]};
                break;
            }
            failures++;
            u[0]+=delta;
            delta=delta*2;
        }
        if(start!=u[0]){ok=false;repairs++;}
    }
    return ok;
}
FILE* out;
void emit(int t,int dt,Branch const& b){
    fprintf(out,"%d %d",t,dt);
    for(auto x:b.code)fprintf(out," %d",x);
    fprintf(out,"\n");
    for(auto& k:b.uses){
        auto &u=known.at(k);
        if(u[1]<0)continue;
        for(auto v:k)fprintf(out,"%d ",v);
        for(auto v:u)fprintf(out,"%d ",v);
        fprintf(out,"\n");
        if(!trial)u[1]=-u[1];
    }
    fprintf(out,".\n");fflush(out);
}
