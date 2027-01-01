#pragma once
#include "cell.hpp"
struct Advance:Cell{
    Advance(Cell c):Cell(c){}
    // Independent acceptance pass, same device/box arithmetic as the
    // search. Work directly with start and end arrays. A component at
    // the universal guard is discharged by the static proof instead.
    Range accept(Box w,Q k,Q n,int dt)const{
        auto g=guard();
        Q a=g,u=g;
        require(dt>0&&dt<=8000,"step length");
        for(int i=0;i<count();i++){
            require(abs(k[i])<4000000000LL&&abs(n[i])<4000000000LL,"integer range");
            require(n[i]<=g[i],"cap");
            if(n[i]<g[i])a[i]=k[i]+1;
            u[i]=max(a[i],n[i]);
        }
        for(int i=count()-1;i>=0;i--)if(n[i]!=g[i]){
            int s=i%2;
            auto v=u;
            auto constrain=[&](int h,int j){
                v[h]=min(v[h],1+max(a[j]-a[i],n[j]-n[i]));
            };
            if(!inv){
                if(i<4)constrain(i<2?2+s:s,4+s);
                else{constrain(1-s,2+s);constrain(3-s,s);}
            }
            Box z=w;
            if(local(z,i,v,min(a[i],n[i])-1)){
                I current=value(z,i,true);
                require(current*dt<=(n[i]-a[i])*1000,"inflow test");
            }
        }
        return read(w,u);
    }
    Q peak(Q k,Q n)const{
        Q u=guard();
        for(int i=0;i<count();i++)if(n[i]<u[i])u[i]=max(k[i]+1,n[i]);
        return u;
    }
    Q rates(Box w,Q k,Q n,int sign)const{
        Q f{},u=peak(k,n),g=guard();
        for(int i=sign;i<count();i+=2){
            if(n[i]>=g[i])continue;
            Q z=u;
            auto delta=[&](int j){
                I a=n[j]<g[j]?k[j]+1:g[j],b=min(n[j],g[j]);
                return max(a-k[i],b-n[i]+1);
            };
            if(!inv){
                if(i<4)z[i^2]=min(z[i^2],delta(4+sign));
                else{
                    z[1-sign]=min(z[1-sign],delta(2+sign));
                    z[3-sign]=min(z[3-sign],delta(sign));
                }
            }
            f[i]=rate(w,i,z,min(k[i],n[i]-1));
        }
        return f;
    }
    // Fixed sign for one-sided runs, both for witnesses.
    Range run(Box w,Q &k,int dt,int sign=0,int last=1)const{
        Q g=guard(),n=g;
        for(int i=0;i<count();i++)if((i%2)>=sign&&(i%2)<=last)n[i]=min(k[i],g[i]-1);
        for(int pass=0;pass<16;pass++){
            Q m=n;
            for(int s=sign;s<=last;s++){
                auto f=rates(w,k,n,s);
                for(int i=s;i<count();i+=2){
                    I t=min(g[i],k[i]+1+up(dt*f[i],1000));
                    if(!pass)m[i]=t;
                    else if(n[i]<t)m[i]=min(g[i],t+2000);
                }
            }
            if(pass&&m==n){
                auto y=accept(w,k,n,dt);k=n;
                return y;
            }
            n=m;
        }
        throw Lost{"step"};
    }
};
