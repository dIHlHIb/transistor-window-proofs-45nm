#include "binding.hpp"
// Integrate one side, through the end of an inductive prefix, then
// through a finite moving portion. No waveform hypothesis after that.
constexpr int V=970, S=8000;
constexpr Range one{V,V}, zero{0,0};
constexpr Range side{930,990};
int dt=4;
Range old(int s,int e){return s?Range{V-e,V+100}:Range{-100,e};}
struct Prefix{
    int start=0,base=0;
    vector<int> d;
    int get(int j)const{
        if(j<start)return base;
        return j-start<int(d.size())?d[j-start]:V+100;
    }
    int hit(int h)const{
        int i=0;
        while(get(i)<h)i++;
        return i*dt;
    }
};
Advance gate(int f,int bias=0,int C=240){
    Advance c(Cell{one,false});c.fan=f;c.shift=0;c.bias=bias;c.C=C*1000;
    return c;
}
// One constant box, valid for every prefix length. Search signed
// singleton caps and use the guard for every dropped face.
struct Static {
    Q k;
    Range bound;
    Static(Advance const&c,Box w,Box launch,int s,int goal){
        auto g=c.guard(),init=c.initial(launch);
        int m0=int(init[s+2]/c.M);
        for(int y=int(init[s]/c.C);y<goal+20;y++){
            for(int t=-1;t<250;t++){
                k=g;k[s]=I(y)*c.C;
                if(t>=0){
                    int x=m0+t*(m0< -200?4:1);
                    k[s+2]=min(g[s+2],I(x)*c.M);
                    k[s+4]=min(g[s+4],k[s]+k[s+2]);
                }
                bool ok=true;
                for(int i=s;i<c.count();i+=2)if(k[i]<g[i]&&
                    (k[i]<=init[i]||c.rate(w,i,k,k[i]-1)>0)){ok=false;break;}
                if(!ok)continue;
                bound=c.read(w,k);
                if((s?-bound.l:bound.h)<=goal)return;
            }
        }
        cerr<<"lost static "<<c.C<<" "<<c.fan<<" "<<s<<" "<<goal<<" "<<w.a<<" "<<w.b<<endl;
        throw runtime_error("prefix invariant");
    }
};
Range still(Advance c,Range a,Range b,int y,int x,Range goal){
    Box w{a,b,c.wire(),c.mid()},l{a,b,y?one:zero,x?one:zero};
    auto low=Static(c,w,l,1,-goal.l).bound.l;
    auto high=Static(c,w,l,0,goal.h).bound.h;
    cout<<"constant "<<a<<" "<<b<<" "<<Range{low,high}<<endl;
    return {low,high};
}
Prefix first(const Binding& pins){
    auto g=gate(2,-25),c=gate(3,25,960);
    auto top=gate(1,0,960);
    pins.match(g,68,0,1);pins.match(c,76,75,68);pins.match(top,75,64,67);
    auto h=still(top,zero,{-100,1070},1,0,side);
    Q k=g.initial({zero,zero,one,zero}),l=c.initial({h,one,zero,zero});
    Prefix out;
    for(int j=0;j*dt<16000;j++){
        Range a{min(V,j*dt*V/S),min(V,((j+1)*dt*V+S-1)/S)};
        Range b=g.run({a,a,g.wire(),g.mid()},k,dt*1000,1,1);
        Range z=c.run({h,b,c.wire(),c.mid()},l,dt*1000,0,0);
        out.d.push_back(z.h);
    }
    cout<<"C1 "<<out.hit(485)<<endl;
    return out;
}
struct Link {
    int s; // old output
    bool swap;
    Advance c;
    Box w;
    Static init;
    Link(int s,int f,int C,int threshold,int limit,bool rev=false):
      s(s),swap(rev),c(gate(f,s?-25:25,C)),
      w{rev?side:old(!s,threshold),rev?old(!s,threshold):side,c.wire(),c.mid()},
      init(c,w,{rev?side:(s?zero:one),rev?(s?zero:one):side,s?one:zero,zero},s,limit-s*V){
        cout<<"restart "<<s<<" "<<C<<" "<<f<<" "<<init.bound<<endl;
      }
    Prefix propagate(const Prefix &input,int threshold)const{
        Prefix y;
        y.start=input.hit(threshold)/dt;
        y.base=s?V-init.bound.l:init.bound.h;
        Q q=init.k;
        for(int j=y.start;j*dt<120000;j++){
            auto a=old(!s,input.get(j));
            Box b=w;
            (swap?b.b:b.a)=a;
            auto z=c.run(b,q,dt*1000,s,s);
            int e=s?V-z.l:z.h;
            y.d.push_back(e);
            if(e>=V-20)break;
        }
        return y;
    }
};
int main(int argc,char**argv){
    require(argc==3,"early grid dt");load(argv[1]);dt=stoi(argv[2]);
    require(dt==2||dt==4||dt==8,"tick");
    // A=1 B=0 in bits 1..31. Both inverters are held.
    auto inv=gate(1);inv.inv=true;
    still(inv,one,zero,0,0,{-40,60});
    still(inv,zero,zero,1,0,{930,1010});
    Binding pins;
    auto fixed=gate(2);
    still(fixed,{-40,60},{930,1010},1,0,side); // P
    still(fixed,one,zero,1,1,side);            // Gbar
    for(int i=1;i<=31;i++){
        int k=64+12*i;
        pins.match(inv,k+1,2*i,-1);pins.match(inv,k+2,2*i+1,-1);
        pins.match(fixed,k+3,k+1,k+2);pins.match(fixed,k+4,2*i,2*i+1);
    }
    auto y=first(pins);
    int limit=40;
    Link t(1,1,960,limit,limit),c(0,3,960,limit,limit);
    for(int i=1;i<=30;i++){
        int k=64+12*i;
        pins.match(t.c,k+11,k,k+3);pins.match(c.c,k+12,k+11,k+4);
        auto tbar=t.propagate(y,limit);
        auto z=c.propagate(tbar,limit);
        cout<<i+1<<" "<<tbar.hit(485)<<" "<<z.hit(485)<<" step "<<z.hit(485)-y.hit(485)<<endl;
        y=std::move(z);
    }
    Link top(1,1,240,limit,80),last(0,0,240,80,130,true);
    pins.match(top.c,447,436,439);pins.match(last.c,448,440,447);
    auto z=last.propagate(top.propagate(y,limit),80);
    int lo=z.hit(679);
    cout<<"carry32 below 70% through "<<lo<<" ps"<<endl;
    require(lo*3>=135328*2,"1.5");
}
