// Independent numerical challenges. The reference uses unmodified
// general terminal equations apart from the prescribed geometry.
#include "numeric.hpp"
#include "flow.hpp"
#include <random>
#include <fstream>
#include <sstream>
struct Trial {
    double v,t,y,z,H,r,s,dv,dt;
};
struct Hit {Vec y; double time;};
Hit cross(Vec x,double v,double t,double H,int n){
    Reference ref(v,t);
    double h=H/n;
    for(int i=0;i<2*n;i++){
        Vec next=rk4(ref,x,h);
        if(next[2]>=sec && x[2]<sec){
            double l=0,r=h;
            Vec u=next;
            for(int j=0;j<38;j++){
                double m=(l+r)/2;
                u=rk4(ref,x,m);
                if(u[2]<sec)l=m;else r=m;
            }
            return {{sec,u[0],u[1]},i*h+(l+r)/2};
        }
        x=next;
    }
    throw Failure{"no hit"};
}
int main(int argc,char** argv){
    if(argc!=2)return 1;
    std::cout<<std::setprecision(16);
    std::mt19937_64 gen(780234);
    std::uniform_real_distribution<double> rnd(0,1);
    double eq=0,ef=0;
    int tested=0;
    for(int i=0;i<2000;i++){
        double v=supply+(2*rnd(gen)-1)*8e-6,t=temperature+(2*rnd(gen)-1)*.004;
        Vec x;
        for(auto &a:x)a=.00055+rnd(gen)*.13865;
        Reference ref(v,t);Ring<double> core(v,t);
        auto a=ref(x),b=core(x);
        eq=max(eq,norm(a.q-b.q));ef=max(ef,norm(a.f-b.f));
        Ring<Grad> g(axis(v,3),axis(t,4));
        auto r=g({axis(x[0],0),axis(x[1],1),axis(x[2],2)});
        for(int j=0;j<3;j++){
            check(inside(R(a.q[j]),r.q[j][0]) && inside(R(a.f[j]),r.f[j][0]),"independent point");
            tested++;
        }
    }
    std::cout<<tested<<" terminal sums, max |dQ| "<<eq<<" fC, max |dF| "<<ef<<" mA\n";
    std::ifstream in(argv[1]);
    std::string name;int n=0;Trial p;
    while(in>>name>>p.y>>p.z>>p.H>>p.r>>p.s>>n>>p.dv>>p.dt>>p.v>>p.t){
        Vec x={sec,p.y,p.z};
        auto a=cross(x,p.v,p.t,p.H,1024);
        std::cout<<name<<" closure "<<norm(a.y-x)<<" time x3 "<<3*a.time<<" ps\n";
        if(name!="family")continue;
        for(int j=0;j<4;j++){
            auto test=[&](double h){
                Vec u=x;
                if(j<2)u[j+1]+=h;
                return cross(u,p.v+(j==2?h:0),p.t+(j==3?h:0),p.H,640);
            };
            double w=j==3?.0002:2e-7;
            auto l=test(-w),r=test(w);
            std::cout<<"column "<<j+1<<" "<<(r.time-l.time)/(2*w)<<" "<<(r.y-l.y)*(.5/w)<<"\n";
        }
    }
    return n>0?0:1;
}
