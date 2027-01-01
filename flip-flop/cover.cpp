// Re-use the separate range engine from the baseline, including both
// closed exchange orientations. The extra port requests I_D + I_S.
#include <bounds.hpp>
#include <map>
using namespace std;
using Box=array<R,4>;
using Key=array<double,3>;
static map<Key,Finger<R>> bank;
struct Cover {
    int p,j,s,q,limit,budget;
    R unshifted;
    int calls=0,leaves=0;
    double top=-INFINITY;
    bool check(Box b,bool rev,int depth=0){
        if(++calls>budget || depth>100)return false;
        R &a=b[rev?0:2],&h=b[rev?2:0];
        if(a.a>h.b)return true;
        a.b=min(a.b,h.b);h.a=max(h.a,a.a);
        try{
            if(bank.size()>8192)bank.clear();
            auto &f=bank.try_emplace({double(p),b[3].a,b[3].b},p,b[3]).first->second;
            auto z=f.eval(b[0],b[1],b[2],rev,j==3,j,q);
            R x=j==3?-(z.i[0]+z.i[2]):q?z.q[j]:-z.i[j];
            R scaled=x*1000000;
            if(q){
                R range=R(-25,25)/1000;
                if(lo(f.W*(f.p.cgdo+f.fringe)*1e18)<56)throw Split{};
                // Overlap corrected by 56 aF per endpoint, in micro-fC.
                double lower=min(hi(range),hi(R(lo(b[1]))-lo(unshifted)));
                double upper=max(lo(range),lo(R(hi(b[1]))-hi(unshifted)));
                R a=R(lower)*56000,bias=R(upper)*56000;
                if(j==1)scaled=R(lo(R(lo(scaled))-2*a),hi(R(hi(scaled))-2*bias));
                else scaled=R(lo(R(lo(scaled))+bias),hi(R(hi(scaled))+a));
            }
            double u=hi(scaled*s);
            if(u<=limit){top=max(top,u);++leaves;return true;}
        }catch(const Split&){}
        int axis=0;
        double score=0;
        for(int i=0;i<4;i++){
            double weight=i==3?(q?.0008:.0025):i==1?1.:(i==(rev?0:2)?1.3:.55);
            if(q && j!=1){
                if(i==3)weight=.003;
                if(i==2-j)weight=(b[1].b-a.a<.35?.018:.45);
            }
            double d=(b[i].b-b[i].a)*weight;
            if(d>score){score=d;axis=i;}
        }
        double m=(b[axis].a+b[axis].b)*.5;
        if(!(m>b[axis].a && m<b[axis].b))return false;
        auto other=b;
        b[axis].b=other[axis].a=m;
        return check(b,rev,depth+1)&&check(other,rev,depth+1);
    }
};
extern "C" int certify(const int *k,int bound,int budget,int *info){
    try{
        environment();
        Cover a{k[2],k[3],k[4],k[5],bound,budget,R(k[8]+25,k[9]-25)/1000};
        if(a.p<0||a.p>1 || a.j<0 || a.j>3 || abs(a.s)!=1 || (a.j==3&&a.q))return -1;
        auto b=[&](int j){return k[j]||k[j+1]?R(k[j],k[j+1])/1000:R(0);};
        Box x{b(6),b(8),b(10),R(k[0],k[1])};
        bool ok=a.check(x,false)&&a.check(x,true);
        info[0]=a.calls;info[1]=a.leaves;
        if(!ok||!a.leaves||!(a.top>-1e9 && a.top<=bound))return 0;
        info[2]=(int)ceil(a.top);
        return 1;
    }catch(...){return -1;}
}
