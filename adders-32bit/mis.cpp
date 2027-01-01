#include "binding.hpp"
// MSB cone. Pins A and B control the upper and lower series switches.
// Step units in ps. Time zero at the start of all ramps.
constexpr int tick=4, S=8000, V=970;
constexpr Range one{V,V},zero{0,0},held{950,V+100};
struct Measure{
    int lo[3]{},hi[3]{};
    void see(Range r,int t,int dt,bool up){
        if(!up)r=addBox(one,flip(r));
        for(int j=0;j<3;j++){
            int threshold=(3+2*j)*97;
            if(r.h>=threshold&&!lo[j]){require(t>0,"early");lo[j]=t;}
            if(r.l>=threshold&&!hi[j])hi[j]=t+dt;
        }
    }
    Range slew()const{return {(lo[2]-hi[0])*5/2,(hi[2]-lo[0])*5/2};}
    Range delay(int s)const{return {lo[1]-s/2,hi[1]-s/2};}
    void show(string label,int idx,int s)const{
        require(hi[2]&&hi[0]&&lo[1]&&hi[1],"missing hit");
        cout<<label<<" "<<idx<<" "<<s<<" half "<<Range{lo[1],hi[1]}
            <<" delay "<<delay(s)<<" slew "<<slew()<<endl;
    }
};
Advance dev(int f){
    Advance c(Cell{one,false});c.fan=f;c.shift=0;return c;
}
// Check a static signed invariant. Unused faces retain the universal guards.
void stays(int f,bool high,int load){
    Advance c=dev(f);
    c.C=load*1000;
    Binding pins;
    if(load==960||f==2){
        for(int i=0;i<31;i++){
            int k=64+12*i;
            if(!high)pins.match(c,k+12,k+11,k+4);
            else if(f==2)pins.match(c,k+4,2*i,2*i+1);
            else pins.match(c,k+11,k,k+3);
        }
    }else pins.match(c,447,436,439);
    Box w{high?Range{-100,130}:Range{930,1070},
          high?c.wire():Range{930,1070},c.wire(),c.mid()};
    auto g=c.guard();
    int s=high;
    Q init=c.initial({w.a,w.b,high?one:zero,zero});
    for(int y=high?-980:0;y<(high?-940:120);y++)for(int x=1;x<120;x++){
        Q k=g;
        k[s]=y*c.C;k[s+2]=x*c.M;k[s+4]=k[s]+k[s+2];
        bool ok=true;
        for(int i=s;i<6;i+=2)if(k[i]<g[i]&&(k[i]<=init[i]||c.rate(w,i,k,k[i]-1)>0)){ok=false;break;}
        if(!ok)continue;
        auto r=c.read(w,k);
        if(high?r.l>=(f==1?950:930):r.h<=130){
            cout<<"held "<<load<<" "<<f<<" "<<high<<" "<<y<<" "<<x<<" "<<r<<endl;
            return;
        }
    }
    throw runtime_error("no static invariant");
}
// idx 0 upper alone, 1 both, 2 lower alone, 3 upper falling with lower high.
pair<Measure,Measure> sweep(int idx,int slew,bool real,int extra=0){
    Advance c=dev(real?2:0),d=dev(0);
    c.C+=extra*1000;
    if(real){
        Binding pins;
        pins.match(c,440,62,63);pins.match(d,448,440,447);
    }
    auto box=[&](int t,int end){
        Range a{min(V,t*V/slew),min(V,(end*V+slew-1)/slew)};
        if(idx==3)a=addBox(one,flip(a));
        return Box{idx==2?one:a,idx==1||idx==2?a:one,c.wire(),c.mid()};
    };
    Box w=box(0,0);
    w.y=idx==3?zero:one;w.x=idx==2?one:zero;
    Q k=c.initial(w);
    Q l=d.initial({one,held,zero,zero});
    Measure first,last;
    for(int t=0;t<10000;t+=tick){
        auto r=c.run(box(t,t+tick),k,tick*1000);
        first.see(r,t,tick,idx==3);
        if(real){
            auto s=d.run({r,held,d.wire(),d.mid()},l,tick*1000);
            last.see(s,t,tick,true);
        }
        if(first.hi[2]&&(!real||last.hi[2]))break;
    }
    first.show(real?"loaded-G":"table",idx,slew);
    if(real)last.show("carry",idx,slew);
    return {first,last};
}
int main(int argc,char**argv){
    require(argc==2,"mis grid");load(argv[1]);
    // Low bits fixed at 00. Gbar and T stay high, chain stays low.
    Cell loadCell{one,false};loadCell.C=244000;loadCell.fan=0;require(loadCell.invariant(),"pure guard");
    stays(2,true,240);stays(1,true,960);stays(1,true,240);stays(3,false,960);
    Measure g[3],o[3],sta[3];
    for(int i=0;i<3;i++){
        tie(g[i],o[i])=sweep(i,S,true);
        sta[i]=sweep(i,S,false,4).first;
    }
    for(auto rows:{g,o,sta}){
        int top=max(rows[0].hi[1],rows[2].hi[1]);
        cout<<"both minus later single >= "<<rows[1].lo[1]-top<<endl;
        require(top<rows[1].lo[1],"MIS not separated");
    }
    // The table entry itself may be anywhere in its certified interval.
    // Propagate even the larger slew of two different arcs.
    int sl=min(sta[0].slew().l,sta[2].slew().l),sh=max(sta[0].slew().h,sta[2].slew().h);
    require(sl>=500&&sh<=4000,"table domain");
    int last=0;
    for(int s=500;s<=4000;s+=500){
        auto row=sweep(3,s,false).first;
        if(s>=sl/500*500&&s<=(sh+499)/500*500)last=max(last,row.delay(s).h);
    }
    int arrival=max(sta[0].hi[1],sta[2].hi[1])+last;
    cout<<"STA upper "<<arrival<<" MIS lower "<<o[1].lo[1]<<" gap "<<o[1].lo[1]-arrival<<endl;
    require(arrival<o[1].lo[1],"STA not separated");
}
