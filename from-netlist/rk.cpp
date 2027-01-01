// Second path: three terminal derivatives from upstream second/mos.hpp,
// coupled capacitance matrix, explicit RK4. Time in ps, mA, fF and V.
#include <normalized.hpp>
#include <array>
using namespace std;
using Vec=array<double,14>;
extern "C" int trajectory(int n,int nf,const int *pins,const double *w,
        double V,double T,int steps,double h,double *out){
    try{
        if(n>14) return 1;
        Vec x{};
        copy(w,w+n,x.begin());
        Mos dev[]={Mos(getenv("NORMALIZED_CARD"),true,T,Opt{}),Mos(getenv("NORMALIZED_CARD"),false,T,Opt{})};
        for(int i=0;i<=steps;i++){
            copy_n(x.begin(),n,out+i*n);
            if(i==steps) break;
            auto rhs=[&](Vec v,double rel){
                Vec f{};
                array<Vec,14> c{};
                for(int j=0;j<n;j++)c[j][j]=w[n+j];
                for(int a=0;a<nf;a++){
                    int p=pins[4*a],s=p?-1:1;
                    auto line=pins+4*a+1;
                    double b[3],slew[3]={};
                    for(int j=0;j<3;j++){
                        int k=line[j];
                        double u;
                        if(k>=0)u=v[k];
                        else if(k>=-2)u=k==-2?V:0;
                        else{
                            int code=-k-10,duration=code/2;
                            double y=min(1.,h*(i+rel)/duration);
                            u=V*(code&1?1-y:y);
                            if(i*h<duration)slew[j]=(code&1?-V:V)/duration;
                        }
                        if(j==1)u+=w[n*2+a];
                        b[j]=p?V-u:u;
                    }
                    auto r=dev[p].norm(b[0],b[1],b[2]);
                    for(int j=0;j<3;j++)if(line[j]>=0){
                        int k=line[j];f[k]-=s*r.i[j].v;
                        for(int l=0;l<3;l++){
                            double g=r.q[j].d[l];
                            if(line[l]>=0)c[k][line[l]]+=g;
                            else f[k]-=g*slew[l];
                        }
                    }
                }
                for(int j=0;j<n;j++){
                    if(!(abs(c[j][j])>.01))throw runtime_error("zero pivot");
                    for(int k=0;k<n;k++)if(k!=j){
                        double a=c[k][j]/c[j][j];
                        f[k]-=a*f[j];
                        for(int l=j;l<n;l++)c[k][l]-=a*c[j][l];
                    }
                }
                for(int j=0;j<n;j++)f[j]/=c[j][j];
                return f;
            };
            auto add=[&](Vec k,double a){
                Vec y=x;
                for(int j=0;j<n;j++)y[j]+=a*h*k[j];
                return y;
            };
            auto a=rhs(x,0),b=rhs(add(a,.5),.5),c=rhs(add(b,.5),.5),d=rhs(add(c,1),1);
            for(int j=0;j<n;j++){
                x[j]+=h*(a[j]+2*b[j]+2*c[j]+d[j])/6;
                if(!(abs(x[j])<2))return 2;
            }
        }
        return 0;
    }catch(...){return 3;}
}
