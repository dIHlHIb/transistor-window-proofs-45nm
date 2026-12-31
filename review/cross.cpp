// Optional cross-check against the pinned oracle at coincident point inputs.
// One integer temperature per process. Build after the original library.
#include "finger.hpp"
#include "law.hpp"
#include <iomanip>
int main(){
    environment();
    if(Tcell.lo!=Tcell.hi)return 2;
    double err[2]{};
    int band,high,k,j,s,q,left,right,g0,g1,a,b,lim,n;
    long tests=0,miss[2]{};
    while(cin>>band>>high>>k>>j>>s>>q>>left>>right>>g0>>g1>>a>>b>>lim>>n){
        if(Tcell.lo!=band && !(Tcell.lo==85 && high==85))continue;
        Finger<double> independent(k,Tcell.lo);
        for(int mask=0;mask<=8;mask++){
            auto pick=[&](int x,int y,int m){
                return mask==8?(x+y)/2000.:(mask&m?x:y)/1000.;
            };
            double d=pick(left,right,1),g=pick(g0,g1,2),src=pick(a,b,4);
            auto scalar=independent.eval(d,g,src,d<src);
            Box point={B(d),B(g),B(src)};
            auto result=eval(k,point,{d,g,src},d<src);
            for(int term=0;term<3;term++)for(int charge:{0,1}){
                double x=charge?scalar.q[term]:scalar.i[term];
                B interval=charge?result.q[term].v:current(result,term,result.core.v);
                double gap=max(0.,max(x-interval.hi,interval.lo-x));
                if(!isfinite(x))return 3;
                if(gap>0)++miss[charge];
                err[charge]=max(err[charge],gap);
                ++tests;
            }
        }
    }
    if(!tests)return 4;
    cout<<Tcell.lo<<" C "<<tests<<" checks. Outside I,Q "<<miss[0]<<' '<<miss[1]
        <<". Max distance mA,fC "<<setprecision(10)<<err[0]<<' '<<err[1]<<'\n';
}
