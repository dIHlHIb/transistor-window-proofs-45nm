// Independent differential solver. Fixed connectivity, 22 separate offsets.
// Arguments: pin voltages at the start and end of each linear input segment.
#include <normalized.hpp>
#include <array>
using namespace std;
using Vec=array<double,6>;
enum {X,M,K,Y,Q,B,GND,VDD,DATA,CLK,BAR};
struct Circuit{
    double v;
    const double* p;
    Mos n,h;
    static Opt geometry(){
        Opt o;
        o.W=.25e-6;o.ad=.025e-12;o.as=.0275e-12;o.pd=.55e-6;o.ps=.45e-6;
        return o;
    }
    Circuit(const char* path,const double* a):v(a[0]),p(a+2),
        n(path,true,a[1],geometry()),h(path,false,a[1],geometry()){}
    Vec rhs(Vec x,double d,double c,double dd,double dc)const{
        double u[]={x[0],x[1],x[2],x[3],x[4],x[5],0,v,d,c,v-c};
        double slope[]={0,0,0,0,0,0,0,0,dd,dc,-dc};
        array<Vec,6> m{}; Vec f{};
        for(int i=0;i<6;i++)m[i][i]=p[i+6];
        int idx=12;
        auto stamp=[&](const Mos& z,int count,int drain,int gate,int src){
          for(int r=0;r<count;r++){
            double k=z.sgn;
            auto norm=[&](double a){return k>0?a:v-a;};
            auto out=z.norm(norm(u[drain]),norm(u[gate]+p[idx++]),norm(u[src]));
            int wires[]={drain,gate,src};
            for(int i=0;i<3;i++){
                int a=wires[i];if(a>=6)continue;
                f[a]-=k*out.i[i].v;
                for(int j=0;j<3;j++){
                    int b=wires[j];double t=out.q[i].d[j];
                    if(b<6)m[a][b]+=t;else f[a]-=t*slope[b];
                }
            }
          }
        };
        stamp(n,1,X,BAR,DATA);stamp(h,2,X,CLK,DATA);
        stamp(n,2,M,X,GND);stamp(h,3,M,X,VDD);
        stamp(n,1,K,M,GND);stamp(h,2,K,M,VDD);
        stamp(n,1,X,CLK,K);stamp(h,1,X,BAR,K);
        stamp(n,1,Y,CLK,M);stamp(h,1,Y,BAR,M);
        stamp(n,1,Q,Y,GND);stamp(h,2,Q,Y,VDD);
        stamp(n,1,B,Q,GND);stamp(h,1,B,Q,VDD);
        stamp(n,1,Y,BAR,B);stamp(h,1,Y,CLK,B);
        for(int i=0;i<6;i++){
            if(!(abs(m[i][i])>.1))throw runtime_error("pivot");
            for(int j=0;j<6;j++)if(j!=i){
                double r=m[j][i]/m[i][i];f[j]-=f[i]*r;
                for(int b=i;b<6;b++)m[j][b]-=m[i][b]*r;
            }
        }
        for(int i=0;i<6;i++)f[i]/=m[i][i];
        return f;
    }
};
extern "C" int run(const char *path,const int*,const double *u,int steps,const double *drive,double *out){
    try{
        Circuit net(path,u);
        Vec x;
        copy(u+2,u+8,x.begin());
        copy(x.begin(),x.end(),out);
        for(int k=0;k<steps;k++,drive+=3){
            double dt=drive[3]-drive[0],d=drive[1],c=drive[2];
            double dd=(drive[4]-d)/dt,dc=(drive[5]-c)/dt;
            auto add=[&](Vec y,double h){
                for(int i=0;i<6;i++)y[i]=x[i]+y[i]*h;
                return y;
            };
            Vec a=net.rhs(x,d,c,dd,dc);
            Vec b=net.rhs(add(a,dt*.5),d+.5*dt*dd,c+.5*dt*dc,dd,dc);
            Vec e=net.rhs(add(b,dt*.5),d+.5*dt*dd,c+.5*dt*dc,dd,dc);
            Vec f=net.rhs(add(e,dt),drive[4],drive[5],dd,dc);
            for(int i=0;i<6;i++){
                x[i]+=dt*(a[i]+2*b[i]+2*e[i]+f[i])/6;
                if(!(abs(x[i])<2))return 2;
            }
            copy(x.begin(),x.end(),out+6*(k+1));
        }
        return 0;
    }catch(...){return 1;}
}
