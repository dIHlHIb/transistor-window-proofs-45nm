#pragma once
#include "net.hpp"
#include <pair.hpp>
// Separate device implementation for ordinary simulation. Physical
// terminal indices in this assembly are the gate and its successor.
struct Reference {
    Finger<double> n,p;
    double rail;
    Reference(double rail,double T):n(0,T),p(1,T),rail(rail){}
    Row<double> operator()(Vec x)const{
        Row<double> r;
        for(int gate=0;gate<3;gate++){
            int drain=(gate+1)%3;
            Pins<double> a=n.eval(x[drain],x[gate],0,x[drain]<0);
            Pins<double> b=p.eval(rail-x[drain],rail-x[gate],0,x[drain]>rail);
            r.q[gate]+=load*x[gate]+nn*a.q[1]-np*b.q[1];
            r.q[drain]+=nn*a.q[0]-np*b.q[0];
            r.f[gate]+=np*b.i[1]-nn*a.i[1];
            r.f[drain]+=np*b.i[0]-nn*a.i[0];
        }
        return r;
    }
};
template<class F> Mat jac(const F& f,Vec x){
    Mat A;
    for(int i=0;i<3;i++){
        Vec a=x,b=x;
        a[i]+=1e-6;b[i]-=1e-6;
        Vec d=(f(a)-f(b))*500000.;
        for(int j=0;j<3;j++)A[j][i]=d[j];
    }
    return A;
}
template<class G> Vec vel(const G& g,Vec x){
    auto Q=[&](Vec u){return g(u).q;};
    return apply3(inverse(jac(Q,x)),g(x).f);
}
template<class G> Vec rk4(const G& g,Vec x,double h){
    Vec a=vel(g,x),b=vel(g,x+a*(h/2)),c=vel(g,x+b*(h/2)),d=vel(g,x+c*h);
    return x+(a+d+(b+c)*2)*(h/6);
}
