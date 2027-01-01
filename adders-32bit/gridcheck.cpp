#include <normalized.hpp>
#include "lookup.hpp"
#include <random>
#include <climits>
// Independent tree-index, interval coverage and terminal probes.
void axis(const Axis &a,const Grid &u,int stride){
    require(u.n()==a.n&&a.n*a.n<(1<<17),"key");
    for(int i=0;i<a.n;i++)for(int j=i;j<a.n;j++){
        auto &q=a.lists[i*a.n+j];vector<int> nodes;
        for(int k=0;k<q.count;k++)nodes.push_back(q.idx[k]/stride);
        vector<int> leaf(a.n);
        while(!nodes.empty()){
            int z=nodes.back();nodes.pop_back();
            if(z>=a.n)leaf.at(z-a.n)++;
            else{nodes.push_back(2*z);nodes.push_back(2*z+1);}
        }
        for(int k=0;k<a.n;k++)require(leaf[k]==int(k>=i&&k<=j),"partition");
    }
    for(int x=a.base;x<=a.last;x++)for(int y=x;y<=a.last;y++){
        int r=a.key({x,y}),i=r/a.n,j=r%a.n;
        require(i<=j&&u.edge[i]<=x&&u.edge[j+1]>=y,"coverage");
    }
}
int main(int argc,char**argv){
    TableLifetime release;
    require(argc==2,"gridcheck grid");
    load(argv[1]);mt19937_64 rng(451231);
    auto num=[&](){return (rng()>>11)*0x1p-53;};
    int checks=0;double margin[7];fill(margin,margin+7,1e12);
    for(auto &t:tab){
        axis(t->d,t->D,4*t->G.n()*t->S.n());
        axis(t->g,t->G,2*t->S.n());axis(t->s,t->S,1);
        for(int i=0;i<11;i++){
            Mos m(getenv("NORMALIZED_CARD"),t->kind!=1,80+i*.5,Opt{});
            for(int b=0;b<10000;b++){
                int u[3];for(auto &k:u)k=int(rng()%1401)-150;
                if(t->kind!=2)u[2]=0;
                if(b%10==0)u[0]=u[2];
                auto pick=[&](int v){return Range{v-int(rng()%31),v+int(rng()%31)};};
                Range d=pick(u[0]),g=pick(u[1]),s=t->kind==2?pick(u[2]):Range{0,0};
                auto &q=t->get(d,g,s);
                auto v=[](int x){return .001*x;};
                for(int j=0;j<4;j++){
                    auto value=[&](Range r,int k){return j==0?v(u[k]):j==1?v(r.l):j==2?v(r.h):v(r.l)+num()*v(r.h-r.l);};
                    double x=value(d,0),y=value(g,1),z=value(s,2);
                    auto p=m.norm(x,y,z);
                    for(int k=0;k<7;k++){
                        double a=1e6*(k<3?p.q[k].v:k==6?-(p.i[0].v+p.i[2].v):-p.i[k-3].v);
                        double slack=min(q.v[2*k]-a,q.v[2*k+1]+a);
                        require(slack>=0,"model challenge");margin[k]=min(margin[k],slack);
                    }
                    checks++;
                }
            }
        }
    }
    cout<<"All 1D integer boxes and canonical segments covered. "<<checks<<" model points. Minimum signed slack";
    for(auto a:margin)cout<<" "<<a;
    cout<<endl;
    return 0;
}
