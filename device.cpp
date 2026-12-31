// Upper bounds for single physical terminals in bulk-normalized coordinates.
// Loaded once per temperature interval, with TL and TH already set.
#include "law.hpp"
#include <queue>
#include <climits>
#include <string>
using namespace std;

namespace {
struct Cell {
    Box b;
    double top;
    bool operator<(Cell const& t) const {return top<t.top;}
};
struct Query {
    int k, term, sign, charge;
    int budget;
    double tol;
    priority_queue<Cell> q;
    double guess=-INFINITY;
    long start;
    int axis(Box const& b){
        int j=0;
        for(int i:{1,2}) if(width(b[i])>width(b[j]))j=i;
        return j;
    }
    void split(Box b){
        int j=axis(b);
        auto c=b;
        double m=b[j].mid();
        if(width(b[j])<1e-7 || !(b[j].lo<m && m<b[j].hi))
            throw logic_error("unresolved domain");
        b[j].hi=c[j].lo=m;
        add(b);
        add(c);
    }
    void add(Box b){
        if(calls-start>2000000)throw logic_error("domain budget");
        double hi=-INFINITY,estimate=-INFINITY;
        auto visit=[&](const Four& f,Box part,Point o){
            B z=charge?full(f.q[term],part,o):-current(f,term,full(f.core,part,o));
            B w=sign==1?z:-z;
            require(isfinite(w.lo)&&isfinite(w.hi)&&w.lo<=w.hi,"bad result");
            hi=max(hi,w.hi);
            estimate=max(estimate,w.mid());
        };
        try{ pieces(k,b,visit); }
        catch(runtime_error const&){split(b);return;}
        if(!isfinite(hi))throw logic_error("missing half");
        q.push({b,hi});
        // This heuristic changes only when we stop subdividing.
        if(width(b[axis(b)])<.018)guess=max(guess,estimate);
    }
    double bound(Box b){
        start=calls;
        add(b);
        while((calls-start<budget || q.top().top>100.) && q.top().top>guess+tol){
            auto c=q.top();
            if(width(c.b[axis(c.b)])<.002)break;
            q.pop();
            split(c.b);
        }
        return q.top().top;
    }
};
string last;
}
extern "C" const char *why(){return last.c_str();}
extern "C" long count_eval(){return calls;}
extern "C" int upper(int tl,int th,int pol,int term,int sign,int charge,
                     int budget,int tolerance,const int *edges){
    try {
        require(tl==Tcell.lo && th==Tcell.hi,"stale temperature");
        require((pol==0||pol==1)&&term>=0&&term<=2&&abs(sign)==1,"bad query");
        Box b;
        for(int i=0;i<3;i++)b[i]=B(edges[i*2],edges[i*2+1])/1000;
        Query a{pol,term,sign,charge,budget,tolerance/1e6,{}};
        B scaled=B(a.bound(b))*1000000;
        require(scaled.mag()<2e9,"bound overflow");
        return (int)ceil(scaled.hi);
    } catch(exception const& e){last=e.what();return INT_MAX;}
}
