// Recheck each minimum over matching requests. Input from prepare.py.
#include "finger.hpp"
#include <iostream>
#include <iomanip>
#include <map>
#include <random>
#include <filesystem>
#include <chrono>
using namespace std;
using Box=array<R,4>; // D G S temperature
struct Test {
    int l,u,p,j,sign,q,d0,d1,g0,g1,s0,s1,ceil,count;
    bool read(){return bool(cin>>l>>u>>p>>j>>sign>>q>>d0>>d1>>g0>>g1>>s0>>s1>>ceil>>count);}
    Box box(){
        auto v=[](int a,int b){return a==0&&b==0?R(0):R(a,b)/1000;};
        return {v(d0,d1),v(g0,g1),v(s0,s1),R(l,u)};
    }
};
static map<array<double,3>,Finger<R>> models;
struct Search {
    Test t;
    long calls=0,budget=0,leaves=0;
    double top=-INFINITY;
    bool certify(Box b,bool rev,int depth){
        if(++calls>budget || depth>100)return false;
        R &a=b[rev?0:2],&h=b[rev?2:0];
        if(a.a>h.b)return true;
        a.b=min(a.b,h.b); h.a=max(h.a,a.a);
        try {
            array<double,3> key{double(t.p),b[3].a,b[3].b};
            if(models.size()>8192)models.clear();
            auto &f=models.try_emplace(key,t.p,b[3]).first->second;
            auto y=f.eval(b[0],b[1],b[2],rev);
            double v=hi((t.q?y.q[t.j]:-y.i[t.j])*t.sign*1000000);
            if(v<=t.ceil){top=max(top,v);leaves++;return true;}
        }catch(const Split&){}
        int axis=0;
        double score=0;
        for(int i=0;i<4;i++){
            double weight=i==3?(t.q?.0008:.0025):i==1?1.:(i==(rev?0:2)?1.3:.55);
            if(t.q && t.j!=1){
                if(i==3)weight=.003;
                if(i==2-t.j)weight=(b[1].b-a.a<.35?.018:.45);
            }
            double s=(b[i].b-b[i].a)*weight;
            if(s>score){score=s;axis=i;}
        }
        double m=(b[axis].a+b[axis].b)*.5;
        if(!(m>b[axis].a && m<b[axis].b))return false;
        auto other=b;
        b[axis].b=other[axis].a=m;
        return certify(b,rev,depth+1)&&certify(other,rev,depth+1);
    }
};
void sample(Test t,int id){
    mt19937_64 gen(id);
    double best=-INFINITY;array<double,4> at{};long count=0;
    auto test=[&](double x,double y,double z,double c){
        auto f=Finger<double>(t.p,c);
        auto run=[&](bool rev){
            auto o=f.eval(x/1000,y/1000,z/1000,rev);
            double v=t.sign*(t.q?o.q[t.j]:-o.i[t.j])*1e6;
            if(!isfinite(v))throw runtime_error("nonfinite sample");
            if(v>best){best=v;at={x,y,z,c};}
            ++count;
        };
        if(x>=z)run(false);
        if(x<=z)run(true);
    };
    for(int i=0;i<16;i++)test(i&1?t.d0:t.d1,i&2?t.g0:t.g1,i&4?t.s0:t.s1,i&8?t.l:t.u);
    for(int k=0;k<64;k++){
        auto pick=[&](int a,int b){return a+(b-a)*generate_canonical<double,53>(gen);};
        double x=pick(t.d0,t.d1),y=pick(t.g0,t.g1),z=pick(t.s0,t.s1),c=pick(t.l,t.u);
        test(x,y,z,c);
        int a=max(t.d0,t.s0),b=min(t.d1,t.s1);
        if(a<=b){
            double s=pick(a,b);
            test(s,y,s,c);
            for(double h:{-1.e-6,1.e-6}){
                if(s+h>=t.d0&&s+h<=t.d1)test(s+h,y,s,c);
            }
        }
    }
    cout<<id<<' '<<t.q<<' '<<count<<' '<<t.ceil-best;
    for(double a:at)cout<<' '<<a;
    cout<<'\n';
}
int main(int argc,char**argv){
    environment();
    if(argc!=2)return 2;
    int id=0,budget=stoi(argv[1]);Test t;
    cout<<setprecision(17);
    auto start=chrono::steady_clock::now();
    while(t.read()){
        ++id;
        if(id%64==1){
            if(filesystem::space(".").available<4000000000ULL)return 3;
            cout.flush();
        }
        if(!budget){sample(t,id);continue;}
        Search s{t,0,budget};
        bool ok=s.certify(t.box(),false,0)&&s.certify(t.box(),true,0);
        cout<<id<<' '<<t.q<<' '<<ok<<' '<<s.calls<<' '<<s.leaves<<' '<<(ok?s.top:INFINITY)<<' '<<t.ceil<<' '<<t.count<<'\n';
    }
    cerr<<id<<" requests in "<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<" s\n";
}
