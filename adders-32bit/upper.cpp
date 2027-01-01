#include "advance.hpp"
#include <string>
using Wave = vector<int>;
using Pair = array<Wave,2>;
#ifdef WIDE
constexpr int dt=8, L=1600, F=2200, shiftH=584, shiftL=616, allowance=8;
Range supply{970,975};
#else
constexpr int dt=4, L=1240, F=1880, shiftH=596, shiftL=604, allowance=0;
constexpr Range supply{970,975};
#endif
constexpr int U=8000, H=8000/dt;
Range port(int s,int e){
    require(e>=0&&e<=supply.h+100,"envelope domain");
    return s?Range{max(-100,supply.h-e-allowance),supply.h+100}:Range{-100,e};
}
int distanceTo(int s,Range y){return s?supply.h-y.l-allowance:y.h;}
bool dominates(const Q &a,const Q &b){
    for(int i=0;i<6;i++)if(a[i]<b[i])return false;
    return true;
}
int loops=0,steps=0;
// b=2 denotes absent pin. Round the envelope to a nonincreasing
// sequence of upper limits on distance from the desired rail.
Wave solve(const Pair &in,int a,int b,int fan,bool link){
    Advance c(Cell{supply,b==2});c.fan=fan;c.C=link?960000:240000;
    int s=!(a&&b);
    Q k=c.guard();
    Wave out;
    vector<Q> history;
    int end=int(in[a].size())-1;
    for(int j=0;j<=end+4000;j++){
        Box w{port(a,in[a][min(j,end)]),port(b,60),c.wire(),c.mid()};
        if(j>=end)history.push_back(k);
        auto r=c.run(w,k,dt*1000,s,s);steps++;
        out.push_back(distanceTo(s,r));
        if(j>=max(end,2000/dt)){
            int n=int(history.size());
            for(int l=0;l<min(n,100);l++){
                if(dominates(history[n-1-l],k)){
                    // Input bounds have become constant. The same
                    // sequence can be replayed starting at this endpoint.
                    int tail=*max_element(out.end()-1-l,out.end());
                    out.resize(max(int(out.size()),5*H+1),tail);
                    for(int i=j;i>=0;i--)out[i]=max(out[i],out[i+1]);
                    loops++;
                    return out;
                }
            }
        }
    }
    throw runtime_error("no inductive tail");
}
Pair proposeShape(){
    Pair in;
    for(auto &x:in)x.assign(H+1,0);
    for(int rep=0;rep<6;rep++){
        Pair next=in;
        for(int s=0;s<2;s++){
            auto r=solve(in,1-s,1,3,true);
            auto cross=find_if(r.begin(),r.end(),[](int e){return e<=supply.l/2;})-r.begin();
            int dc=max(0,int(cross)-(s?shiftH:shiftL)*4/dt);
            for(int i=0;i<=H;i++)next[s][i]=clamp(r.at(i+dc)+2,60,supply.h+100);
        }
        in=next;
    }
    return in;
}
void verify(const string &shape){
    loops=steps=0;
#ifndef WIDE
    for(int f=0;f<=3;f++)for(bool inv:{false,true})for(int C:{240000,960000}){
        if(C==960000&&(inv||(f!=1&&f!=3)))continue;
        for(Range v:{supply,Range{970,970}}){
            Cell c{v,inv};c.fan=f;c.C=C;
            require(c.invariant(true),"guard");
        }
    }
    cout<<"guard OK"<<endl;
#endif
    Pair stable{{{60},{60}}};
    int slow=0;
    for(int f=0;f<=2;f++)for(int a=0;a<2;a++)for(int b=0;b<3;b++){
        auto r=solve(stable,a,b,f,false);
        auto ready=find_if(r.begin(),r.end(),[](int x){return x<=60;})-r.begin();
        cout<<"logic "<<f<<" "<<a<<b<<" "<<ready*dt<<" tail "<<r.back()<<endl;
        slow=max(slow,int(ready)*dt);
    }
    require(slow<=L,"logic");
    Pair in=proposeShape();
    int R=0;
    for(int s:{0,1}){
        require(in[s].back()==60,"tail");
        for(int j=0;j<=H;j++){
            require(in[s][j]>=60&&(!j||in[s][j]<=in[s][j-1]),"shape");
            if(in[s][j]>60)R=max(R,(j+1)*dt);
        }
    }
    for(int f:{1,3})for(int a=0;a<2;a++)for(int b=0;b<2;b++){
        auto r=solve(in,a,b,f,true);
        auto &target=in[!(a&&b)];
        int d=0;
        for(int j=0;j<=H;j++){
            while(d<3*H&&r.at(d+j)>target[j])d++;
            require(r.at(d+j)<=target[j],"shape lost");
        }
        cout<<"link "<<f<<" "<<a<<b<<" "<<d*dt<<" tail "<<r.back()<<endl;
        require(d*dt<=F,"link");
    }
    int T=U+5*L+62*F+R;
#ifdef WIDE
    require(R<=5104,"wide recovery");
#endif
    cout<<"recovery "<<R<<" stop "<<T<<" steps "<<steps<<" loops "<<loops<<endl;
    ofstream file(shape);file.exceptions(ios::failbit|ios::badbit);
    for(int j=0;j<=H;j++)file<<dt*j<<" "<<in[0][j]<<" "<<in[1][j]<<"\n";
    file.close();
}
int main(int argc,char**argv){
    require(argc==3,"upper grid shape");
    load(argv[1]);
#ifdef WIDE
    // First run wide.cpp for the voltage guards on these same bands.
    for(int v=970;v<=1025;v+=5){
        supply={v,v+5};
        cout<<"supply "<<supply<<endl;
        verify(string(argv[2])+to_string(v)+".tsv");
    }
#else
    verify(argv[2]);
#endif
}
