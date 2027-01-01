// Implicit trapezoids in total charge. Solve each nonlinear step with a
// secant update of an approximate inverse, initially shunt-only.
#include "finger.hpp"
#include <vector>
#include <string>
using namespace std;
namespace {
constexpr int limit=14;
using Vec=array<double,limit>;
struct Net {
    int n, nf;
    const int *connections;
    const double *settings;
    double rail;
    Finger<double> type[2];
    struct Balance { Vec charge{},into{}; };
    Balance stamp(Vec x,double time){
        Balance b;
        for(int k=0;k<n;k++)b.charge[k]=settings[n+k]*x[k];
        auto bias=[&](int i){
            if(i>=0)return x[i];
            if(i==-1)return 0.;
            if(i==-2)return rail;
            // controls encoded as -10-period*2-(1 if falling)
            int k=-i-10;
            double t=min(1.,time/(k/2));
            return rail*(k%2?1-t:t);
        };
        for(int i=0;i<nf;i++){
            auto m=connections+4*i;
            int pol=m[0],s=1-2*pol;
            double u[3];
            for(int j=0;j<3;j++){
                double p=bias(m[j+1]);
                if(j==1)p+=settings[2*n+i];
                u[j]=(p-rail*pol)*s;
            }
            auto o=type[pol].eval(u[0],u[1],u[2],u[0]<u[2]);
            for(int j=0;j<3;j++){
                int k=m[j+1];
                if(k>=0){
                    b.charge[k]+=s*o.q[j];
                    b.into[k]-=s*o.i[j];
                }
            }
        }
        return b;
    }
    void solve(double *trace,int steps,double step){
        Vec x{};
        for(int k=0;k<n;k++)trace[k]=x[k]=settings[k];
        Balance prev=stamp(x,0);
        for(int a=1;a<=steps;a++){
            array<Vec,limit> H{};
            for(int k=0;k<n;k++)H[k][k]=1/settings[n+k];
            Vec last{},dx{};
            for(int it=0;;it++){
                Balance b=stamp(x,a*step);
                Vec r{};
                double worst=0;
                for(int k=0;k<n;k++){
                    r[k]=b.charge[k]-prev.charge[k]-(b.into[k]+prev.into[k])*(step/2);
                    if(!isfinite(r[k]))throw runtime_error("residual");
                    worst=max(worst,abs(r[k]));
                }
                if(worst<2e-11){
                    prev=b;
                    for(int k=0;k<n;k++)trace[a*n+k]=x[k];
                    break;
                }
                if(it>=18)throw runtime_error("secant solve");
                if(it){
                    Vec y{};
                    double norm=0;
                    for(int k=0;k<n;k++){y[k]=r[k]-last[k];norm+=sqr(y[k]);}
                    if(norm<=0)throw runtime_error("singular update");
                    for(int k=0;k<n;k++){
                        double err=dx[k];
                        for(int j=0;j<n;j++)err-=H[k][j]*y[j];
                        for(int j=0;j<n;j++)H[k][j]+=err*y[j]/norm;
                    }
                }
                last=r;
                for(int k=0;k<n;k++){
                    dx[k]=0;
                    for(int j=0;j<n;j++)dx[k]-=H[k][j]*r[j];
                    x[k]+=dx[k];
                }
            }
        }
    }
};
}
extern "C" int trajectory(int n,int nf,const int *pins,const double *params,
    double rail,double temp,int steps,double step,double *out){
    try {
        environment();
        if(n>limit)return 1;
        Net net{n,nf,pins,params,rail,{{0,temp},{1,temp}}};
        net.solve(out,steps,step);
        return 0;
    }catch(Split){return 2;}catch(...){return 3;}
}
