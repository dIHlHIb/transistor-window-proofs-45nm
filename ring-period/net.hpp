#pragma once
#include "core.hpp"
template<class T> using V=array<T,3>;
template<class T> using M=array<V<T>,3>;
template<class T> V<T> operator+(V<T> a,V<T> b){
    for(int i=0;i<3;i++)a[i]=a[i]+b[i];
    return a;
}
template<class T> V<T> operator-(V<T> a,V<T> b){
    for(int i=0;i<3;i++)a[i]=a[i]-b[i];
    return a;
}
template<class T,class S> V<T> operator*(V<T> a,S b){
    for(auto &x:a)x=x*b;
    return a;
}
template<class T> V<T> apply3(const M<T>& m,V<T> x){
    V<T> z{};
    for(int i=0;i<3;i++)for(int k=0;k<3;k++)z[i]=z[i]+m[i][k]*x[k];
    return z;
}
template<class T> M<T> inverse(M<T> a){
    M<T> b;
    for(int i=0;i<3;i++)for(int j=0;j<3;j++){
        int r=(i+1)%3,s=(i+2)%3,c=(j+1)%3,d=(j+2)%3;
        b[j][i]=a[r][c]*a[s][d]-a[r][d]*a[s][c];
    }
    T det=0;
    for(int i=0;i<3;i++) det=det+a[0][i]*b[i][0];
    above(det,0,"det");
    for(auto &row:b) row=row*(T(1)/det);
    return b;
}
using Vec=V<double>;
using Mat=M<double>;
inline double norm(Vec a){return max({fabs(a[0]),fabs(a[1]),fabs(a[2])});}
inline std::ostream& operator<<(std::ostream& o,Vec a){
    return o<<"("<<a[0]<<","<<a[1]<<","<<a[2]<<")";
}
constexpr double load=1.5;
constexpr int nn=2,np=3;
constexpr double supply=.17, temperature=0;
constexpr double sec=.085;
template<class T> struct Row { V<T> q{},f{}; };
template<class T> struct Ring {
    Fet<T> n,p;
    T rail;
    Ring(T rail,T temp):n(0,temp),p(1,temp),rail(rail){}
    Row<T> operator()(const V<T>& x)const{
        Row<T> r;
        r.q=x*load;
        for(int i=0;i<3;i++){
            int g=(i+2)%3;
            auto a=n(x[i],x[g]),b=p(rail-x[i],rail-x[g]);
            for(int k=0;k<2;k++){
                int j=k?g:i;
                r.q[j]=r.q[j]+nn*a[k]-np*b[k];
                r.f[j]=r.f[j]-nn*a[k+2]+np*b[k+2];
            }
        }
        return r;
    }
};
