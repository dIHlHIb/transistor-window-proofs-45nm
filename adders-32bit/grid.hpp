#pragma once
#include <array>
#include <vector>
#include <stdexcept>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <string>
using namespace std;
struct Limits {
    // D,G,S charge, then D,G,S and D+S inflow. Positive then negative.
    int v[14];
    void empty(){fill(v,v+14,-1000000000);}
    void fail(){fill(v,v+14,1000000000);}
    void add(const Limits& b){for(int i=0;i<14;i++) v[i]=max(v[i],b.v[i]);}
};
struct Grid {
    vector<int> edge;
    int n()const{return int(edge.size())-1;}
    Grid(int which){
        if(which==0){edge={0,0};return;}
        int x=-240;
        while(x<1320){
            edge.push_back(x);
#ifdef WIDE
            if(which==1)x+=6;
            if(which==2||which==4)x+=x<420?12:24;
            if(which==3)x+=16;
#else
            if(which==1)x+=x< -60||x>=1100?14:x<90?2:4;
            if(which==2)x+=x< -48||x>=1104?48:x<120?6:x<360?12:24;
            if(which==3)x+=x<0||x>=1100?32:8;
            if(which==4)x+=x< -42?30:x<90?3:x<270?6:x<450?12:x<1110?36:60;
#endif
        }
        edge.push_back(x);
    }
};
struct Geometry {
    int kind;
    Grid D,G,S;
    Geometry(int k):kind(k),D(k==2?2:1),G(k==2?3:1),S(k==2?4:0){}
};
