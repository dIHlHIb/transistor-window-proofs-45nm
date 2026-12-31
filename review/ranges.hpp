// Endpoints for a derivative-free second calculation. C++17, nearest,
// gradual underflow, no fast math or contraction. No host exp/log for bounds.
#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <limits>
#include <cfenv>
using std::min;
using std::max;
struct Split {};
inline void environment(){
    static_assert(std::numeric_limits<double>::is_iec559 && sizeof(double)==8);
    volatile double m=std::numeric_limits<double>::min();
    if(std::fegetround()!=FE_TONEAREST || m*.5==0) throw std::runtime_error("FP environment");
}
struct R {
    double a,b;
    R(double x=0): a(x),b(x){}
    R(double x,double y):a(x),b(y){
        if(!(a<=b && a > -1e240 && b < 1e240)) throw Split{};
    }
};
inline double lo(double x){return x;}
inline double hi(double x){return x;}
inline double lo(R x){return x.a;}
inline double hi(R x){return x.b;}
inline double pad(double x){return std::abs(x)*0x1p-50+1e-280;}
inline R wide(double a,double b){return {a-pad(a),b+pad(b)};}
template<class T> T deci(double x){return wide(x,x);}
template<> inline double deci<double>(double x){return x;}
inline R operator-(R x){return {-x.b,-x.a};}
inline R operator+(R x,R y){return wide(x.a+y.a,x.b+y.b);}
inline R operator-(R x,R y){return wide(x.a-y.b,x.b-y.a);}
inline R operator*(R x,R y){
    if(x.a>=0 && y.a>=0)return wide(x.a*y.a,x.b*y.b);
    if(x.b<=0 && y.b<=0)return wide(x.b*y.b,x.a*y.a);
    if(x.a>=0)return wide(x.b*y.a,(y.b<=0?x.a:x.b)*y.b);
    if(y.a>=0)return wide(x.a*y.b,x.b*(x.b<=0?y.a:y.b));
    return wide(min(x.a*y.b,x.b*y.a),max(x.a*y.a,x.b*y.b));
}
inline R operator/(R x,R y){
    if(y.a<=0 && y.b>=0) throw Split{};
    return x*wide(1/y.b,1/y.a);
}
inline double pos(double x){return max(0.,x);}
inline R pos(R x){return {pos(x.a),pos(x.b)};}
inline R join(R x,R y){return {min(x.a,y.a),max(x.b,y.b)};}
inline double join(double x,double){return x;} // no point straddles a branch
inline R cut(R x,double a,double b){return {max(x.a,a),min(x.b,b)};}
inline double cut(double x,double a,double b){return min(b,max(a,x));}
inline double sqr(double x){return x*x;}
inline R sqr(R x){return pos(x*x);}
inline double rt(double x){return std::sqrt(x);}
inline R rt(R x){
    if(x.a<0)throw Split{};
    return pos(wide(rt(x.a),rt(x.b)));
}
inline double power2exp(double x){
    if(!(std::abs(x)<400)) throw Split{};
    double z=x/4096,t=1.;
    for(int i=12;i;i--)t=1+z*t/i;
    for(int i=0;i<12;i++)t=t*t;
    return t;
}
inline R Ex(R x){return {power2exp(x.a)*(1.-3e-11),power2exp(x.b)*(1.+3e-11)};}
inline double Ex(double x){return std::exp(x);}
inline double odd(double z){
    double r=1./35;
    for(int i=33;i>0;i-=2) r=1./i+z*z*r;
    return 2*z*r;
}
inline double reduceLog(double x){
    if(!(x>0)) throw Split{};
    int e;
    double m=std::frexp(x,&e);
    if(m<.75){m*=2;--e;}
    return e*0.69314718055994530942+odd((m-1)/(m+1));
}
inline R Ln(R x){return {reduceLog(x.a)-2e-12,reduceLog(x.b)+2e-12};}
inline double Ln(double x){return std::log(x);}
inline R logPlus(double x){
    if(std::abs(x)>.25)return Ln(1+R(x));
    double y=odd(x/(2+x)),e=std::abs(y)*2e-13+1e-280;
    return {y-e,y+e};
}
inline R L1(R x){return {lo(logPlus(x.a)),hi(logPlus(x.b))};}
inline double L1(double x){return std::log1p(x);}
template<class T>T powr(T a,T p){return Ex(p*Ln(a));}
inline R arc(R x){
    if(std::max(std::abs(x.a),std::abs(x.b))>.06)throw Split{};
    R a=0;
    for(int i=19;i>0;i-=2)a=R(1)/i-x*x*a;
    return x*a+R(-1e-24,1e-24);
}
inline double arc(double x){return std::atan(x);}
// A function increasing in each explicit argument. Implicit arguments
// captured by the lambda remain intervals at both endpoints.
template<class F,class... A> R inc(F f,R x,A... xs){
    return {lo(f(R(x.a),R(xs.a)...)),hi(f(R(x.b),R(xs.b)...))};
}
template<class F,class... A> double inc(F f,double x,A... xs){return f(x,xs...);}
