// Independent bias checks and numerical counterexample search. No proof decisions.
#include "mos.hpp"
#include <array>
#include <vector>
#include <random>
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <limits>
using namespace std;

namespace {
string failure;
struct Test {
    const char *path;
    mt19937 rng{1067};
    map<pair<int,double>,Mos> table;
    Mos& model(int k,double c){
        auto id=make_pair(k,c);
        if(!table.count(id))table.emplace(id,Mos(path,k==0,c,Opt{}));
        return table.at(id);
    }
    long n=0;
    double probe(int *r) {
        // temperature, polarity, terminal, sign, selector, three closed intervals
        double worst=-INFINITY;
        auto sample=[&](double t,double d,double g,double s){
            auto o=model(r[2],t).norm(.001*d,.001*g,.001*s);
            double y=(r[5]?o.q[r[3]].v:-o.i[r[3]].v)*r[4];
            if(!isfinite(y))throw runtime_error("nonfinite pin");
            worst=max(worst,y);++n;
        };
        for(int m=0;m<16;m++)
            sample(r[m&1],r[6+((m>>1)&1)],r[8+((m>>2)&1)],r[10+(m>>3)]);
        for(int j=0;j<16;j++){
            auto p=[&](int a){return r[a]+(r[a+1]-r[a])*(rng()/4294967296.);};
            double t=r[0]+(r[1]-r[0])*(j%5)/4.;
            double d=p(6),g=p(8),s=p(10);
            sample(t,d,g,s);
            double lo=max(r[6],r[10]),hi=min(r[7],r[11]);
            if(lo<=hi)sample(t,(lo+hi)/2,g,(lo+hi)/2);
        }
        return worst;
    }
};
Test* test=nullptr;
constexpr int N=8;
using Vec=array<double,N>;
struct Circuit {
    struct FET {int k,wire[3];double delta;};
    vector<FET> mos;
    Vec cap;
    int n;
    double V,T;
    struct State { Vec q{},i{}; array<Vec,N> jac{}; };
    State eval(const Vec& x,double t){
        State a;
        for(int j=0;j<n;j++){a.q[j]=cap[j]*x[j];a.jac[j][j]=cap[j];}
        for(auto &m:mos){
            Vec u{};
            double sign=m.k?-1:1;
            for(int j=0;j<3;j++){
                int w=m.wire[j];
                // -1 ground, -2 rail, +/- duration encoded as -10-2*t-bit
                double v=w>=0?x[w]:w==-1?0:V;
                if(w<=-10){
                    int z=-10-w;double f=min(1.,t/(z/2));
                    v=V*((z&1)?1-f:f);
                }
                if(j==1)v+=m.delta;
                u[j]=m.k?V-v:v;
            }
            auto a0=test->model(m.k,T).norm(u[0],u[1],u[2]);
            for(int j=0;j<3;j++)if(m.wire[j]>=0){
                int l=m.wire[j];
                a.q[l]+=sign*a0.q[j].v;
                a.i[l]-=sign*a0.i[j].v;
                for(int h=0;h<3;h++)if(m.wire[h]>=0)
                    a.jac[l][m.wire[h]]+=a0.q[j].d[h];
            }
        }
        return a;
    }
    Vec solve(array<Vec,N> a,Vec r){
        for(int j=0;j<n;j++){
            if(!(abs(a[j][j])>1e-6))throw runtime_error("pivot");
            for(int i=0;i<n;i++)if(i!=j){
                double f=a[i][j]/a[j][j];
                for(int h=j;h<n;h++)a[i][h]-=f*a[j][h];
                r[i]-=f*r[j];
            }
        }
        for(int j=0;j<n;j++)r[j]/=a[j][j];
        return r;
    }
    // Explicit midpoint for total charge. Invert Q at the midpoint and end.
    State invert(Vec& x, const Vec& q,double t){
        for(int k=0;k<10;k++){
            auto a=eval(x,t);double err=0;Vec r{};
            for(int j=0;j<n;j++){
                r[j]=q[j]-a.q[j];
                if(!isfinite(r[j]))throw runtime_error("charge");
                err=max(err,abs(r[j]));
            }
            if(err<1e-10)return a;
            auto dx=solve(a.jac,r);
            for(int j=0;j<n;j++)x[j]+=dx[j];
        }
        throw runtime_error("inversion");
    }
    void run(Vec x,int steps,double dt,double *y){
        auto a=eval(x,0);
        for(int j=0;j<n;j++)y[j]=x[j];
        for(int k=1;k<=steps;k++){
            Vec qhalf{},qend{};
            for(int j=0;j<n;j++)qhalf[j]=a.q[j]+dt*.5*a.i[j];
            auto mid=invert(x,qhalf,dt*(k-.5));
            for(int j=0;j<n;j++)qend[j]=a.q[j]+dt*mid.i[j];
            a=invert(x,qend,k*dt);
            for(int j=0;j<n;j++)y[k*n+j]=x[j];
        }
    }
};
}
extern "C" void prepare(const char *cardfile){test=new Test{cardfile};}
extern "C" const char *problem(){return failure.c_str();}
extern "C" long samples(){return test->n;}
extern "C" double probe(int *r){
    try{return test->probe(r);}catch(exception const& e){failure=e.what();return NAN;}
}
extern "C" int simulate(int n,int count,int steps,double dt,double rail,double temp,
                       int* wire,double* data,double* y){
    try{
        if(n>N)throw runtime_error("node count");
        Circuit c;c.n=n;c.V=rail;c.T=temp;
        Vec start{};
        for(int j=0;j<n;j++){start[j]=data[j];c.cap[j]=data[n+j];}
        for(int j=0;j<count;j++){
            int *p=wire+4*j;
            c.mos.push_back({p[0],{p[1],p[2],p[3]},data[2*n+j]});
        }
        c.run(start,steps,dt,y);return 0;
    }catch(exception const& e){failure=e.what();return 1;}
}
