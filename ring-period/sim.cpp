#include "numeric.hpp"
#include <vector>
// Fixed-step, implicit in total wire charge. All times in ps.
#ifdef FINE_GRID
constexpr double residualLimit=2e-14;
constexpr int methods=2,warmup=1,span=1;
constexpr int counts[]={5120,10240,20480,40960};
#else
constexpr int warmup=12,span=24;
constexpr int counts[]={20,40,80,160,320,640};
#endif
#ifdef FINE_GRID
#elif defined TIGHT_RESIDUAL
constexpr double residualLimit=2e-15;
constexpr int methods=2;
#else
constexpr double residualLimit=2e-14;
constexpr int methods=3;
#endif
struct Stats{int worst=0;double resid=0;};
Vec implicit(const Reference& ref,Vec x,Vec q,double w,Stats& stats){
    auto residual=[&](Vec u){
        auto r=ref(u);
        return r.q-q-r.f*w;
    };
    for(int i=0;i<12;i++){
        Vec r=residual(x);
        if(norm(r)<residualLimit){
            stats.worst=max(stats.worst,i);stats.resid=max(stats.resid,norm(r));return x;
        }
        x=x-apply3(inverse(jac(residual,x)),r);
        for(auto v:x)check(std::isfinite(v),"nonfinite");
    }
    throw Failure{"Newton"};
}
double simulate(const Reference& ref,int method,Vec x,double h,Stats& stats,int warm,int cycles){
    Row<double> a=ref(x),b=a;
    std::vector<double> hits;
    for(int k=0;k<200000;k++){
        Vec y{};
        if(method==0)y=implicit(ref,x,a.q+a.f*(h/2),h/2,stats);
        if(method==1)y=k?implicit(ref,x,(a.q*4-b.q)*(1./3),2*h/3,stats)
                       :implicit(ref,x,a.q,h,stats);
        if(method==2)y=rk4(ref,x,h);
        if(x[0]<sec && y[0]>=sec){
            hits.push_back((k+(sec-x[0])/(y[0]-x[0]))*h);
            if(int(hits.size())==warm+cycles+1)return (hits.back()-hits[warm])/cycles;
        }
        b=a;x=y;a=ref(x);
    }
    throw Failure{"no crossings"};
}
int main(int argc,char**argv){
    if(argc!=4)return 1;
    Vec x={sec,atof(argv[1]),atof(argv[2])};
    double P=3*atof(argv[3]);
    Reference ref(supply,temperature);
    std::cout<<std::setprecision(17)<<"method,N,h_ps,mean_ps,worst_iterations,max_residual_fC\n";
    for(int method=0;method<methods;method++){
        for(int N:counts){
            if(method==2 && N<320)continue;
            const char *label=method==0?"trap":method==1?"BDF2":"RK4";
            double h=P/N;
            Stats stats;
            std::cout<<label<<","<<N<<","<<h<<",";
            try{
                double mean=simulate(ref,method,x,h,stats,warmup,span);
                std::cout<<mean<<","<<stats.worst<<","<<stats.resid<<"\n";
            }catch(...){std::cout<<"failed,,\n";}
        }
    }
}
