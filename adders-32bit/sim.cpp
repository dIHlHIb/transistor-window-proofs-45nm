// Diagnostic simultaneous total-charge simulation. No proof decision
// uses floating trajectory output.
#include "finger.hpp"
#include "deck.hpp"
#include <iomanip>
#include <sstream>
using Vec=vector<double>;
const double vdd=.97;
struct Mos {
    int p,d,g,s;double off;
    double a=100,b=100,c=100;
    Pins<double> last{};
};
struct PairQ {Vec q,f;};
struct Sim{
    Finger<double> finger[2]={{0,85},{1,85}};
    vector<Mos> mos;
    Vec cap,v;
    vector<int> nodes;
    int count=0;
    void reset(int n){cap.assign(n,0);v.assign(n,0);nodes.clear();mos.clear();}
    void fet(int p,int d,int g,int s,double off=0){mos.push_back({p,d,g,s,off});}
    PairQ stamp(){
        PairQ r{Vec(v.size()),Vec(v.size())};
        for(int n:nodes)r.q[n]=cap[n]*v[n];
        for(auto &m:mos){
            int p=m.p,s=1-2*p;
            double d=s*(v[m.d]-p*vdd),g=s*(v[m.g]+m.off-p*vdd);
            double x=m.s==-1?0:s*(v[m.s]-p*vdd);
            if(m.a!=d||m.b!=g||m.c!=x){
                m.last=finger[p].eval(d,g,x,d<x);m.a=d;m.b=g;m.c=x;
            }
            auto add=[&](int i,int j){
                if(i>=0&&cap[i]>0){r.q[i]+=s*m.last.q[j];r.f[i]-=s*m.last.i[j];}
            };
            add(m.d,0);add(m.g,1);add(m.s,2);
        }
        return r;
    }
    void next(PairQ &start,double dt){
        for(int n:nodes)v[n]+=dt*start.f[n]/cap[n];
        for(int j=0;j<40;j++){
            auto b=stamp();double e=0;
            for(int n:nodes){
                double dv=(start.q[n]-b.q[n]+dt*.5*(start.f[n]+b.f[n]))/cap[n];
                require(isfinite(dv),"finite iteration");e=max(e,abs(dv));v[n]+=dv;
            }
            if(e<2e-10){start=std::move(b);return;}
        }
        throw runtime_error("convergence");
    }
    void run(string name,int mode,int dt){
        reset(5000);ifstream net(name+".net");
        string line,word;int ng;
        getline(net,line);net>>word>>ng;
        int oldA=mode==0?-2:0,oldB=0;
        if(mode==2)oldB=1u<<31;
        if(mode==3)oldA=1u<<31;
        for(int i=0;i<32;i++){
            v[2*i]=(unsigned(oldA)>>i&1)*vdd;
            v[2*i+1]=(unsigned(oldB)>>i&1)*vdd;
        }
        int mid=name=="ripple"?448:3573;
        for(int i=0;i<ng;i++){
            int y,a,b,f;char op;
            net>>y>>op>>a>>b>>f;
            double off=0;
            if(!mode){
                int slot=(y-64)%12;
                if(y==68||(slot==11&&y!=75))off=-.025;
                if(slot==0)off=.025;
            }
            cap.at(y)=op=='L'?960:240;
            nodes.push_back(y);
            v[y]=(v[a]&&(b==-1||v[b]))?0:vdd;
            fet(1,y,a,-1,off);
            if(b==-1)fet(0,y,a,64,off);
            else{
                int x=++mid;nodes.push_back(x);
                cap.at(x)=50;v.at(x)=v[a]&&!v[b]?vdd:0;
                fet(1,y,b,-1,off);fet(0,y,a,x,off);fet(0,x,b,64,off);
            }
        }
        int y=0;
        net>>word;
        require(word=="outputs"&&name=="ripple"&&mid==704,"deck");
        for(int i=0;i<33;i++)net>>y;
        require(y==448&&mos.size()==1280,"pin");
        auto q=stamp();double h50=0;
        for(int t=dt;t<=135328;t+=dt){
            double z=vdd*min(1.,t/8000.),prev=v[y];
            if(mode==0)v[0]=v[1]=z;
            else{
                if(mode!=3)v[62]=z;
                if(mode!=2)v[63]=z;
            }
            next(q,dt);
            if(t%10000==0)cout<<"step "<<mode<<" "<<t<<" "<<v[y]<<endl;
            auto cross=[&](double r){return t-dt+dt*(r*vdd-prev)/(v[y]-prev);};
            if(v[y]>=.5*vdd&&!h50)h50=cross(.5);
            if(v[y]>=.7*vdd){
                cout<<"case "<<mode<<" dt "<<dt<<" half "<<h50<<" high "<<cross(.7)<<endl;
                if(mode==0)require(t>=90716&&t<=135328,"witness check");
                if(mode==1)require(h50>=5604&&h50<=5976,"MIS check");
                if(mode==2)require(h50>=4988&&h50<=5428,"top check");
                if(mode==3)require(h50>=5064&&h50<=5400,"bottom check");
                return;
            }
        }
        throw runtime_error("no hit");
    }
};
#ifndef TABLE
int main(int argc,char**argv){
    cout<<fixed<<setprecision(6);
    require(argc==2,"sim dt");int dt=stoi(argv[1]);
    require(dt==2||dt==4,"step");
    for(int m:{1,2,3,0})Sim().run("ripple",m,dt);
}
#endif
