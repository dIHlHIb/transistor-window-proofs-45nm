// Signed terminal supremum over a rectangular box. Corners only set the
// desired precision. The returned value is always from interval evaluation.
#include <pair.hpp>
#include <map>
using namespace std;
using Box=array<R,4>;
static map<array<double,3>,Finger<R>> bank;
static map<array<int,2>,Finger<double>> scalar;
struct Bound {
    int p,j,s,q,visits=0;
    double target=-INFINITY,top=-INFINITY;
    template<class N> N get(const Pins<N> &z)const{
        N y=j==3 ? -(z.i[0]+z.i[2]) : q?z.q[j]:-z.i[j];
        return s*y*1000000;
    }
    void probe(const int *k) {
        for(int t:{k[0],k[1]}){
            auto &f=scalar.try_emplace({p,t},p,t).first->second;
            for(int a:{k[2],k[3]})for(int g:{k[4],k[5]})for(int b:{k[6],k[7]}){
                auto z=f.eval(.001*a,.001*g,.001*b,a<b,j==3);
                target=max(target,get(z));
            }
        }
    }
    void cover(Box b,bool rev,int depth=0){
        if(++visits>25000 || depth>64)throw Split{};
        R &a=b[rev?0:2],&h=b[rev?2:0];
        if(a.a>h.b)return;
        a.b=min(a.b,h.b);h.a=max(h.a,a.a);
        try{
            if(bank.size()>8192)bank.clear();
            auto &f=bank.try_emplace({double(p),b[3].a,b[3].b},p,b[3]).first->second;
            auto z=f.eval(b[0],b[1],b[2],rev,j==3);
            double u=hi(get(z));
            if(u<=max(target,top) || visits>800 || depth>19){top=max(top,u);return;}
        }catch(const Split&){}
        int axis=-1;
        double score=0;
        for(int i=0;i<4;i++){
            double weight=i==3?(q?.001:.0022):i==1?1.:(i==(rev?0:2)?1.4:.43);
            if(q && j!=1 && i==2-j)weight=b[1].b-a.a<.35?.05:.6;
            double d=(b[i].b-b[i].a)*weight;
            if(d>score){score=d;axis=i;}
        }
        if(axis<0)throw Split{};
        double m=(b[axis].a+b[axis].b)*.5;
        if(!(m>b[axis].a && m<b[axis].b))throw Split{};
        auto other=b;
        b[axis].b=other[axis].a=m;
        cover(b,rev,depth+1);cover(other,rev,depth+1);
    }
};
extern "C" int upper(const int *k,int p,int j,int s,int q,int qa,int ia,int rel,int *res){
    try{
        environment();
        if(p<0||p>1||j<0||j>3||(j==3&&q)||abs(s)!=1||(q!=0&&q!=1))return 0;
        Bound a{p,j,s,q};
        a.probe(k);
        a.target+=q?qa:ia+abs(a.target)*rel*.001;
        auto b=[&](int j){return k[j]||k[j+1]?R(k[j],k[j+1])/1000:R(0);};
        Box x{b(2),b(4),b(6),R(k[0],k[1])};
        a.cover(x,false);a.cover(x,true);
        if(!(abs(a.top)<1e9))return 0;
        *res=(int)ceil(a.top);
        return a.visits;
    }catch(...){return 0;}
}
