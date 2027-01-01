// three implementations of the device law at random terminal voltages: package's own (finger), upstream second (Mos), normalized and raw card
#include <pair.hpp>
#include <normalized.hpp>
#include <random>
#include <cstdio>
int main(int c,char**v){
  std::mt19937_64 r(7);std::uniform_real_distribution<double> U(-.2,1.18);
  double w[7]={},s[7]={};
  for(int pm=0;pm<2;pm++)for(double T:{80.,85.}){
    Finger<double> f(pm,T);Mos m(v[1],!pm,T,Opt{});
    for(int i=0;i<200000;i++){double d=U(r),g=U(r),x=U(r);auto a=f.eval(d,g,x,d<x);auto b=m.norm(d,g,x);
      for(int k=0;k<7;k++){double p=k<3?a.q[k]:a.i[k-3],q=k<3?b.q[k].v:k==6?b.i[0].v+b.i[2].v:b.i[k-3].v;
        w[k]=std::max(w[k],std::abs(p-q));s[k]=std::max(s[k],std::abs(p));}}
  }
  for(int k=0;k<7;k++)printf("%d max diff %.3g of max %.3g\n",k,w[k],s[k]);
}
