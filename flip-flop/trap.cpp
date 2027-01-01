// Implicit trapezoids in total charge. Solve each nonlinear step with a
// secant update of an approximate inverse, initially diagonal.
#include <pair.hpp>
#include <vector>
#include <string>
using namespace std;
namespace {
constexpr int limit=6;
using Vec=array<double,limit>;
struct Net {
    int n, nf;
    const int *connections;
    const double *settings;
    const double *drive;
    Finger<double> type[2];
    struct Balance { Vec charge{},into{}; };
    Balance stamp(Vec x,int time){
        Balance b;
        for(int k=0;k<n;k++)b.charge[k]=settings[n+k]*x[k];
        auto bias=[&](int i){
            if(i>=0)return x[i];
            return drive[5*time-1-i];
        };
        for(int i=0;i<nf;i++){
            auto m=connections+4*i;
            int pol=m[0],s=1-2*pol;
            double u[3];
            for(int j=0;j<3;j++){
                double p=bias(m[j+1]);
                if(j==1)p+=settings[2*n+i];
                u[j]=(p-drive[1]*pol)*s;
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
    void solve(double *trace,int steps,const double *input){
        Vec x{};
        for(int k=0;k<n;k++)trace[k]=x[k]=settings[k];
        Balance prev=stamp(x,0);
        for(int a=1;a<=steps;a++){
            double step=input[3*a]-input[3*a-3];
            array<Vec,limit> H{};
            for(int k=0;k<n;k++)H[k][k]=1/(settings[n+k]+1.9);
            Vec last{},dx{};
            for(int it=0;;it++){
                Balance b=stamp(x,a);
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
                if(it>=32)throw runtime_error("secant solve");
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
extern "C" int run(const char *,const int *pins,const double *u,int steps,const double *input,double *out){
    try {
        environment();
        vector<double> v;
        for(int i=0;i<=steps;i++){
            v.insert(v.end(),{0,u[0],input[3*i+1],input[3*i+2],u[0]-input[3*i+2]});
        }
        Net net{6,22,pins,u+2,v.data(),{{0,u[1]},{1,u[1]}}};
        net.solve(out,steps,input);
        return 0;
    }catch(Split){return 2;}catch(...){return 3;}
}
