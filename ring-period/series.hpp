// N < 0: independent partial derivatives. N > 0: ordinary Taylor
// coefficients (already divided by factorial), including order N.
#pragma once
#include "core.hpp"
inline R sym(double x){return {-x,x};}
inline double mag(R x){return max(-x.a,x.b);}
inline double mid(R x){return .5*(x.a+x.b);}
inline bool inside(R x,R y){return y.a<x.a && x.b<y.b;}
inline std::ostream& operator<<(std::ostream& o,R x){return o<<"["<<x.a<<","<<x.b<<"]";}
template<int N> struct Series {
    static constexpr int n=N<0?-N:N;
    array<R,n+1> a{};
    Series(R z){a[0]=z;}
    Series(double z=0){a[0]=z;}
    R& operator[](int i){return a[i];}
    friend Series operator-(Series x){for(auto &u:x.a)u=-u;return x;}
    friend Series operator+(Series x,const Series& y){
        for(int i=0;i<=n;i++)x[i]=x[i]+y.a[i];
        return x;
    }
    friend Series operator-(Series x,const Series& y){
        for(int i=0;i<=n;i++)x[i]=x[i]-y.a[i];
        return x;
    }
    friend Series operator*(Series x,Series y){
        Series z(x[0]*y[0]);
        for(int i=1;i<=n;i++){
            z[i]=x[0]*y[i]+x[i]*y[0];
            if constexpr(N>0)for(int j=1;j<i;j++)z[i]=z[i]+x[j]*y[i-j];
        }
        return z;
    }
    friend Series operator/(Series x,Series y){
        R r=R(1)/y[0];
        Series z(x[0]*r);
        for(int i=1;i<=n;i++){
            R u=x[i]-z[0]*y[i];
            if constexpr(N>0)for(int j=1;j<i;j++)u=u-z[j]*y[i-j];
            z[i]=u*r;
        }
        return z;
    }
    friend Series sqr(Series x){return x*x;}
    friend Series rt(Series x){
        above(x[0],0,"sqrt derivative");
        Series y(rt(x[0]));
        R r=R(.5)/y[0];
        for(int i=1;i<=n;i++){
            R u=x[i];
            if constexpr(N>0)for(int j=1;j<i;j++)u=u-y[j]*y[i-j];
            y[i]=u*r;
        }
        return y;
    }
    friend Series Ex(Series x){
        Series y(Ex(x[0]));
        for(int i=1;i<=n;i++){
            y[i]=x[i]*y[0];
            if constexpr(N>0)for(int j=1;j<i;j++)y[i]=y[i]+x[j]*y[i-j]*j/i;
        }
        return y;
    }
    static Series logImpl(Series x, R z){
        Series y(z);
        R r=R(1)/x[0];
        for(int i=1;i<=n;i++){
            R u=x[i];
            if constexpr(N>0)for(int j=1;j<i;j++)u=u-x[i-j]*y[j]*j/i;
            y[i]=u*r;
        }
        return y;
    }
    friend Series Ln(Series x){return logImpl(x,Ln(x[0]));}
    friend Series L1(Series x){
        R z=L1(x[0]);x[0]=1+x[0];return logImpl(x,z);
    }
    friend Series arc(Series x){
        for(int i=1;i<=n;i++)check(mag(x[i])==0,"nonconstant atan");
        return arc(x[0]);
    }
};
using Grad=Series<-5>;
