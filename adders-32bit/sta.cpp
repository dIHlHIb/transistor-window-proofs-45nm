// One output load coordinate for each used fanout. 30 to 70 percent
// width divided by 0.4 is the duration of the equivalent linear ramp.
#define TABLE
#include "sim.cpp"
#include <map>
struct Entry{double delay,slew;};
struct Table{
    map<int,Entry> tab;
    Entry get(double s){
        auto p=tab.lower_bound(int(ceil(s)));
        require(p!=tab.end()&&s>=tab.begin()->first,"slew outside table");
        if(p->first==s)return p->second;
        auto q=prev(p);double f=(s-q->first)/(p->first-q->first);
        return {q->second.delay*(1-f)+p->second.delay*f,q->second.slew*(1-f)+p->second.slew*f};
    }
};
Entry point(char op,int f,int pin,int rising,int slew,int dt){
    Sim s;s.reset(6);s.nodes={2};s.cap[2]=(op=='L'?960:240)+2*f;
    s.v[1-pin]=vdd;s.v[pin]=rising?0:vdd;s.v[2]=rising?vdd:0;
    s.fet(1,2,0,-1);
    if(op=='I')s.fet(0,2,0,4);
    else{
        s.cap[3]=50;s.nodes.push_back(3);s.v[3]=pin&&rising?vdd:0;
        s.fet(1,2,1,-1);s.fet(0,2,0,3);s.fet(0,3,1,4);
    }
    double hits[3]{};
    auto state=s.stamp();
    auto progress=[&](){return rising?1-s.v[2]/vdd:s.v[2]/vdd;};
    for(int t=0;t<20000;){
        int h=t<slew?min(slew-t,dt):dt;
        double was=progress(),p=min(1.,(t+h)/double(slew));
        s.v[pin]=vdd*(rising?p:1-p);
        s.next(state,h);
        double z=progress();
        for(int j=0;j<3;j++){
            double r=.3+.2*j;
            if(!hits[j]&&z>=r)hits[j]=t+h*(r-was)/(z-was);
        }
        if(hits[2])return {hits[1]-.5*slew,2.5*(hits[2]-hits[0])};
        t+=h;
    }
    throw runtime_error("horizon");
}
using Key=tuple<char,int,int,int>;
map<Key,Table> lib;
struct Transition{
    int steady=-1; // 0 or 1 when constant
    double arrive[2]={-1e9,-1e9},slew[2]{};
};
void propagate(string name,bool fixed){
    ifstream in(name+".net");string line;getline(in,line);
    string key;int n;in>>key>>n;
    Transition x[4096];
    x[64].steady=0;
    for(int i=0;i<64;i++){
        if(fixed&&i<62)x[i].steady=0;
        else for(int r=0;r<2;r++)x[i].arrive[r]=4000,x[i].slew[r]=8000;
    }
    for(int j=0;j<n;j++){
        int z,a,b,f;char op;in>>z>>op>>a>>b>>f;
        int sa=x[a].steady,sb=op=='I'?1:x[b].steady;
        if(sa==0||sb==0)x[z].steady=1;
        else if(sa==1&&sb==1)x[z].steady=0;
        else for(int pin=0;pin<(op=='I'?1:2);pin++){
            auto &u=x[pin?b:a];if(u.steady>=0)continue;
            for(int r:{0,1}){
                auto e=lib.at({op,f,pin,r}).get(u.slew[r]);
                x[z].arrive[!r]=max(x[z].arrive[!r],u.arrive[r]+e.delay);
                x[z].slew[!r]=max(x[z].slew[!r],e.slew);
            }
        }
    }
    int pin=-1,last=0;double critical=0;
    in>>key;
    for(int j=0;j<33;j++){
        in>>last;
        for(auto t:x[last].arrive)if(t>critical)pin=j,critical=t;
    }
    cout<<name<<(fixed?" low31_zero":" all")<<" max "<<critical<<" output "<<pin
        <<" carry rise "<<x[last].arrive[1]<<" fall "<<x[last].arrive[0]<<endl;
    if(fixed&&name=="ripple")require(x[last].arrive[1]<=5588,"case");
}
int main(int argc,char**argv){
    require(argc==3,"sta dt output");int dt=stoi(argv[1]);
    require(dt==2||dt==4,"dt");
    ofstream out(argv[2]);out.exceptions(ios::failbit|ios::badbit);
    out<<"gate,fanout,pin,rising_input,slew,delay,out_slew\n"<<setprecision(12);
    cout<<fixed<<setprecision(4);
    for(char op:{'I','N','L'})for(int f=0;f<=3;f++){
        if(op=='L'?f%2==0:f==3)continue;
        for(int p=0;p<(op=='I'?1:2);p++)for(int r=0;r<2;r++){
            auto &t=lib[{op,f,p,r}];
            for(int s:{100,250,500,1000,1500,2000,2500,3000,3500,4000,5000,6000,8000,12000}){
                Entry a=point(op,f,p,r,s,dt);
                t.tab[s]=a;
                out<<op<<","<<f<<","<<p<<","<<r<<","<<s<<","<<a.delay<<","<<a.slew<<"\n";
            }
        }
    }
    for(string name:{"ripple","tree"})for(bool fixed:{false,true})propagate(name,fixed);
    out.close();
}
