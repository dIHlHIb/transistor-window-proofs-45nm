#pragma once
#include "grid.hpp"
#include "deck.hpp"
#include <memory>
struct Lost{const char*why;int detail=0;};
struct Slice{
    int count=0,idx[20];
};
struct Axis {
    int n,base,last;
    vector<Slice> lists;
    vector<int> a,b;
    Axis(Grid g,int stride):n(g.n()),base(g.edge.front()),last(g.edge.back()),lists(n*n){
        for(int i=0;i<n;i++)for(int j=i;j<n;j++){
            auto &v=lists[i*n+j];
            for(int l=i+n,r=j+n+1;l<r;l/=2,r/=2){
                if(l%2)v.idx[v.count++]=(l++)*stride;
                if(r%2)v.idx[v.count++]=(--r)*stride;
            }
            require(v.count>0&&v.count<=20,"segment count");
        }
        for(int x=base;x<=last;x++){
            a.push_back(min(n-1,int(upper_bound(g.edge.begin(),g.edge.end(),x)-g.edge.begin())-1));
            b.push_back(max(0,int(lower_bound(g.edge.begin(),g.edge.end(),x)-g.edge.begin())-1));
        }
    }
    int key(Range r)const{
        if(r.l<base||r.h>last||r.h<r.l)throw Lost{"grid",r.l<base?r.l:r.h};
        int l=a[r.l-base];return l*n+max(l,b[r.h-base]);
    }
};
struct Table:Geometry{
    Axis d,g,s;
    vector<Limits> t;
    struct Entry {uint64_t id=0;Limits q;};
    static constexpr int M=1<<18;
    vector<Entry> cache;
    Table(FILE*f,int k):Geometry(k),d(D,4*G.n()*S.n()),g(G,2*S.n()),s(S,1),
        t(8*D.n()*G.n()*S.n()),cache(M){
        int A=4*g.n*s.n,B=2*s.n;
        for(int i=d.n;i<2*d.n;i++){
            for(int j=g.n;j<2*g.n;j++){
                Limits *l=&t[i*A+j*B];
                require(fread(l+s.n,sizeof(Limits),s.n,f)==size_t(s.n),"grid truncated");
                for(int u=s.n-1;u>0;u--){l[u]=l[2*u];l[u].add(l[2*u+1]);}
            }
            for(int j=g.n-1;j>0;j--)for(int u=1;u<B;u++){
                auto &l=t[i*A+j*B+u];l=t[i*A+2*j*B+u];l.add(t[i*A+(2*j+1)*B+u]);
            }
        }
        for(int i=d.n-1;i>0;i--)for(int j=B;j<A;j++){
            auto &l=t[i*A+j];l=t[2*i*A+j];l.add(t[(2*i+1)*A+j]);
        }
    }
    const Limits& get(Range D,Range G,Range S){
        int x=d.key(D),y=g.key(G),z=s.key(S);
        uint64_t id=1+((uint64_t(x)<<34)|(uint64_t(y)<<17)|z);
        auto &a=cache[(id*11400714819323198485ull)>>(64-18)];
        if(a.id!=id){
            Limits q;q.empty();
            auto &X=d.lists[x],&Y=g.lists[y],&Z=s.lists[z];
            for(int i=0;i<X.count;i++)for(int j=0;j<Y.count;j++){
                auto l=t.data()+X.idx[i]+Y.idx[j];
                for(int u=0;u<Z.count;u++)q.add(l[Z.idx[u]]);
            }
            if(abs(q.v[0])>=1000000000)throw Lost{"invalid grid block"};
            a.q=q;a.id=id;
        }
        return a.q;
    }
};
unique_ptr<Table> tab[3];
struct TableLifetime{
    ~TableLifetime(){for(auto &p:tab)p.reset();}
};
void load(const char*file){
    FILE *f=fopen(file,"rb");require(f,"no grid");
    for(int i=0;i<3;i++)tab[i]=make_unique<Table>(f,i);
    require(fgetc(f)==EOF&&feof(f)&&fclose(f)==0,"grid size");
}
