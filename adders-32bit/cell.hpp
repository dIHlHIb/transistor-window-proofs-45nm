#pragma once
#include "lookup.hpp"
using I=int64_t;
inline I up(I a,I b){return a/b+(a%b>0);}
inline int clip(I a){require(abs(a)<1000000000,"narrow");return int(a);}
Range flip(Range v){return {-v.h,-v.l};}
Range addBox(Range v,Range w){return {v.l+w.l,v.h+w.h};}
Range either(Range a,Range b){return {min(a.l,b.l),max(a.h,b.h)};}
bool intersect(Range &r,Range u){
    r.l=max(r.l,u.l);r.h=min(r.h,u.h);return r.l<=r.h;
}
ostream& operator<<(ostream&o,Range a){return o<<'['<<a.l<<','<<a.h<<']';}
using Q=array<I,6>; // y,-y,x,-x,(y+x),-(y+x)
struct Box { Range a,b,y,x; };
struct Cell{
    Range V;
    bool inv=false;
    int C=240000,M=50000; // micro-fC/mV
    int fan=3;
    int shift=25,bias=0;
    Range wire()const{return {-100,V.h+100};}
    Range mid()const{return {-205,V.h+205};}
    int count()const{return inv?2:6;}
    // Terminal, polarity, orientation, sign, destination. kind 2 is upper N.
    I term(int kind,Range d,Range g,Range s,int pin,int sign,bool current)const{
        if(kind==1){d=addBox(V,flip(d));g=addBox(V,flip(g));sign^=1;}
        int off=pin==1?0:(kind==1?-bias:bias);
        int width=pin==1?25:shift;
        g=addBox(g,{off-width,off+width});
        return tab[kind]->get(d,g,s).v[6*current+2*pin+sign];
    }
    I value(Box w,int i,bool flow)const{
        int sign=i%2;
        Range r{0,0};
        bool y=i/2!=1,x=i>=2;
        I total=0;
        if(y){
            total+=term(1,w.y,w.a,r,0,sign,flow);
            if(inv)total+=term(0,w.y,w.a,r,0,sign,flow);
            else total+=term(1,w.y,w.b,r,0,sign,flow);
            if(fan){
                I p=term(1,wire(),w.y,r,1,sign,flow);
                I n=max({term(0,mid(),w.y,r,1,sign,flow),
                         term(0,wire(),w.y,r,1,sign,flow),
                         term(2,wire(),w.y,mid(),1,sign,flow)});
                total+=fan*(p+n);
            }
        }
        if(!inv){
            if(x)total+=term(0,w.x,w.b,r,0,sign,flow);
            total+=term(2,w.y,w.a,w.x,!x?0:!y?2:3,sign,flow);
        }
        return total;
    }
    Q initial(Box w)const{
        Q q{};
        for(int i=0;i<(inv?2:4);i++){
            auto r=i<2?w.y:w.x;
            q[i]=I(i<2?C:M)*(i%2?-r.l:r.h)+value(w,i,false);
        }
        for(int i=4;i<count();i++)q[i]=q[i-4]+q[i-2];
        return q;
    }
    // Reduce a box known to have signed charge <= k.
    bool project(Box &w,int i,I k)const{
        Range &r=i<2?w.y:w.x;
        int a=i%2?-r.h:r.l,b=i%2?-r.l:r.h;
        I h=up(k+value(w,i^1,false),i<2?C:M);
        for(int j=0;j<7&&b-a>1&&h>a&&h<b+60;j++){
            int m=(a+b)/2;
            Box z=w;
            auto &p=i<2?z.y:z.x;
            if(i%2)p.h=-m;else p.l=m;
            int t=clip(up(k+value(z,i^1,false),i<2?C:M));
            h=min(h,I(max(m,t)));
            if(t<=m)b=m;else a=m;
        }
        if(i%2)r.l=max(r.l,-clip(h));else r.h=min(r.h,clip(h));
        return r.l<=r.h;
    }
    // Active strip [K_i - 1,K_i]. u upper caps, l lower edge of active cap.
    bool local(Box &w,int i,Q u,I l,bool weighted=false)const{
        if(weighted&&i==0){u[1]=min(u[1],-l);u[2]=min(u[2],u[4]-8*l);}
        else if(weighted&&i==2){u[3]=min(u[3],-l);u[0]=min(u[0],up(u[4]-l,8));}
        else if(weighted&&i==4){
            u[1]=min(u[1],up(u[2]-l,8));
            u[3]=min(u[3],8*u[0]-l);
        }
        else
        if(i<4){
            u[i^1]=min(u[i^1],-l);
            if(!inv)u[i^2]=min(u[i^2],u[4+i%2]-l);
        }else{
            int s=i%2;
            u[1-s]=min(u[1-s],u[2+s]-l);
            u[3-s]=min(u[3-s],u[s]-l);
        }
        for(int j=0;j<4;j++){
            Box old=w;
            for(int h=0;h<(inv?2:4);h++)if(!project(w,h,u[h]))return false;
            if(w.x.l==old.x.l&&w.x.h==old.x.h&&w.y.l==old.y.l&&w.y.h==old.y.h)break;
        }
        return true;
    }
    Range read(Box w,Q u)const{
        for(int j=0;j<4;j++)for(int i=0;i<(inv?2:4);i++)require(project(w,i,u[i]),"empty projection");
        return w.y;
    }
    Q guard()const{
        Q q{};
#ifdef WIDE
        q[0]=I(C)*(V.h+88);q[1]=I(C)*79;
        q[2]=I(M)*(V.h+163);q[3]=I(M)*140;
        q[4]=q[0]+q[2];q[5]=q[1]+I(M)*43;
#else
        q[0]=I(C)*V.h+19500000;q[1]=max(I(18500000),I(C)*34);
        q[2]=I(M)*(V.h+163);q[3]=I(M)*165;
        q[4]=q[0]+q[2];q[5]=q[1]+I(M)*32;
#endif
        return q;
    }
    // Subdivide at most two free gates to preserve complementary control.
    I rate(Box w,int i,Q u,I l,int step=0,bool debug=false,bool weighted=false)const{
        Box v=w;
        auto flow=[&](Box z){return value(z,i,true)+(weighted&&i==4?7*value(z,0,true):0);};
        if(!local(v,i,u,l,weighted))return -100000000;
        I f=flow(v);
        if(!step||f<=0)return f;
        I h=-100000000;Box worst=v;
        for(int a=w.a.l;;a+=step){
            Box part=w;
            part.a={a,min(w.a.h,a+step)};
            for(int b=w.b.l;;b+=step){
                part.b={b,min(w.b.h,b+step)};
                Box z=part;
                if(local(z,i,u,l,weighted)){
                    I t=flow(z);
                    if(t>h)h=t,worst=z;
                }
                if(inv||b+step>=w.b.h)break;
            }
            if(a+step>=w.a.h)break;
        }
        if(debug)cerr<<"face "<<i<<" "<<h<<" "<<worst.a<<worst.b<<worst.y<<worst.x<<endl;
        return h;
    }
    bool invariant(bool debug=false)const{
        Box w{wire(),wire(),wire(),mid()};
        Q init=initial({wire(),wire(),{0,V.h},{0,V.h}}),k=guard();
        if(!inv){
            init[4]=8*init[0]+init[2];
            k[4]=8*k[0]+I(M)*310;
        }
        auto r=read(w,k);
        bool ok=r.l>w.y.l&&r.h<w.y.h;
        if(debug)cerr<<"output "<<r<<" ";
        if(!inv){
            for(int j=0;j<5;j++)for(int i=0;i<4;i++)require(project(w,i,k[i]),"empty");
            ok&=w.x.l>mid().l&&w.x.h<mid().h;
            if(debug)cerr<<"mid "<<w.x;
        }
        if(debug)cerr<<endl;
        for(int i=0;i<count();i++){
            I f=rate(w,i,k,k[i]-1,40,debug,!inv);
            if(debug)cerr<<i<<" slack "<<k[i]-init[i]<<" rate "<<f<<endl;
            ok&=k[i]>init[i]&&f<=0;
        }
        return ok;
    }
};
