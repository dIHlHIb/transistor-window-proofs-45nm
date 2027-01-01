#pragma once
#include "advance.hpp"
// Tie the partial-cone interval runs to physical output ids exported by Lean.
// In addition, decks.py checks every arc, plane of the stack and fanout.
struct Binding {
    struct GateInfo{char op=0;int a=0,b=0,fan=0;};
    array<GateInfo,449> site{};
    array<int,449> cap{};
    Binding(){
        ifstream in("ripple.net");
        string line,k;
        getline(in,line);
        int n=0;
        in>>k>>n;require(k=="gates"&&n==384,"ripple header");
        for(int i=0;i<n;i++){
            int y;GateInfo g{};
            require(bool(in>>y>>g.op>>g.a>>g.b>>g.fan),"gate line");
            require(y>=65&&y<=448&&!site[y].op,"wire");
            site[y]=g;
        }
        getline(in,line);getline(in,line);getline(in,line);
        in>>k>>n;require(k=="caps"&&n==640,"capacitors");
        for(int i=0;i<n;i++){
            int y,c;require(bool(in>>y>>c),"load line");
            if(y>=449)require(c==50,"midpoint");
            else cap.at(y)=c;
        }
    }
    void match(const Cell& c,int y,int a,int b)const{
        auto g=site.at(y);
        require(g.a==a&&g.b==b&&g.fan==c.fan&&cap.at(y)*1000==c.C&&c.M==50000&&
            g.op==(c.inv?'I':c.C==960000?'L':'N'),"point cell binding");
    }
};
