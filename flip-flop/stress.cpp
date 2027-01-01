// Diagnostic only. Independent AD device, at endpoint, interior and tied biases.
#include <normalized.hpp>
#include <vector>
#include <array>
#include <random>
#include <limits>
using namespace std;
extern "C" int stress(const char* file,int n,const int* rows,double* out){
    try{
        mt19937_64 gen(20261231);
        auto unit=[&](){return generate_canonical<double,53>(gen);};
        Opt o;o.W=.25e-6;o.ad=.025e-12;o.as=.0275e-12;o.pd=.55e-6;o.ps=.45e-6;
        vector<Mos> models;
        for(int i=0;i<=16;i++)for(int j=0;j<2;j++)
            models.emplace_back(file,!j,rows[0]+(rows[1]-rows[0])*i/16.,o);
        double least[2]={INFINITY,INFINITY};
        long long count=0;
        for(int i=0;i<n;i++){
            const int *a=rows+13*i;
            if(a[0]!=rows[0]||a[1]!=rows[1])return -1;
            int p=a[2],j=a[3],s=a[4],q=a[5];
            auto check=[&](double d,double g,double z,double shift,int temp){
                auto b=models[2*temp+p].norm(d/1000.,(g+shift)/1000.,z/1000.);
                double y=j==3?-(b.i[0].v+b.i[2].v):(q?b.q[j].v:-b.i[j].v);
                double corrected=s*(y*1e6-(q?shift*(j==1?112:-56):0));
                if(!isfinite(corrected))throw runtime_error("nonfinite");
                least[q]=min(least[q],a[12]-corrected);
                count++;
            };
            auto span=[&](int j){return a[j]+unit()*(a[j+1]-a[j]);};
            for(int k:{0,1}){
                int w=gen()%32;
                check(a[6+(w&1)],w&2?a[8]+25:a[9]-25,a[10+((w>>2)&1)],w&8?25:-25,w&16?16:0);
            }
            double d=span(6),g=a[8]+25+unit()*(a[9]-a[8]-50),z=span(10),h=50*unit()-25;
            int t=gen()%17;
            check(d,g,z,h,t);
            int l=max(a[6],a[10]),u=min(a[7],a[11]);
            if(l<=u){
                double x=l+(u-l)*unit();
                check(x,g,x,h,t);
                if(x+1e-8<=u)check(x,g,x+1e-8,h,t);
            }
        }
        out[0]=least[0];out[1]=least[1];out[2]=count;return 0;
    }catch(...){return -2;}
}
