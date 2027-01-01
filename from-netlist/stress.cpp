// Independent numerical challenge of each port ceiling using the AD
// equations. This is diagnostic only. It is not the interval verifier.
#include <normalized.hpp>
#include <random>
#include <array>
#include <vector>
#include <cmath>
#include <limits>
using namespace std;
extern "C" int stress(const char* file,int n,const int* rows,double* report){
    try{
        mt19937_64 gen(23041231);
        auto value=[&](double a,double b){return a+(b-a)*generate_canonical<double,53>(gen);};
        Opt o;
        vector<Mos> m;
        for(int i=0;i<=16;i++)for(int j=0;j<2;j++){
            double t=rows[0]+(rows[1]-rows[0])*i/16.;
            m.emplace_back(file,!j,t,o);
        }
        double least[2]={INFINITY,INFINITY};
        long long count=0;
        for(int i=0;i<n;i++){
            auto a=rows+13*i;
            if(a[0]!=rows[0] || a[1]!=rows[1])return -1;
            int p=a[2],j=a[3],s=a[4],q=a[5];
            auto check=[&](double d,double g,double z,int temp){
                auto b=m[2*temp+p].norm(d/1000.,g/1000.,z/1000.);
                double y=j==3?-(b.i[0].v+b.i[2].v):(q?b.q[j].v:-b.i[j].v);
                double margin=a[12]-s*y*1.e6;
                if(!isfinite(margin))throw runtime_error("nonfinite");
                least[q]=min(least[q],margin);
                count++;
            };
            for(int k=0;k<16;k++)check(a[6+(k&1)],a[8+((k>>1)&1)],a[10+((k>>2)&1)],k&8?16:0);
            for(int k=0;k<8;k++){
                double d=value(a[6],a[7]),g=value(a[8],a[9]),z=value(a[10],a[11]);
                int t=1+gen()%15;
                check(d,g,z,t);
                if(k==0){
                    int l=max(a[6],a[10]),h=min(a[7],a[11]);
                    if(l<=h){
                        double u=value(l,h);
                        check(u,g,u,t);
                        for(double delta:{-1.e-7,1.e-7})
                            if(l<=u+delta&&u+delta<=h)check(u+delta,g,u,t);
                    }
                }
            }
        }
        report[0]=count;report[1]=least[0];report[2]=least[1];
        return 0;
    }catch(...){return -2;}
}
