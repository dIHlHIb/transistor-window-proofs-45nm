#include "core.hpp"
#include <chrono>
int main(int c,char**v){auto t0=std::chrono::steady_clock::now();Dev D(v[1],{80,82.5,85});
 auto T=[&]{return std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count();};
 for(auto*t:{&D.n,&D.p,&D.u}){printf("pads");for(double p:t->pad)printf(" %.3g",p);printf("  %.1fs\n",T());}
 for(double C:{240.,960.})for(int inv=0;inv<2;inv++)for(int f=0;f<4;f++){if(C>900&&(inv||f%2==0))continue;for(B V:{B{970,975},B{970,970}}){Cell x(&D,inv,C,f,V,{-25,25});x.guards(true);}}
 printf("%.1fs\n",T());}
