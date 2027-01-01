#include "binding.hpp"
template<class F>void reject(const char *msg,F f){
    try{f();}
    catch(Lost const&){cout<<"rejected "<<msg<<endl;return;}
    catch(runtime_error const&){cout<<"rejected "<<msg<<endl;return;}
    throw runtime_error("negative test accepted");
}
int main(int argc,char **argv){
    require(argc==2,"refuse grid");load(argv[1]);
    Binding pins;
    Cell top{{970,970},false};top.fan=1;
    reject("wrong C in partial carry",[&]{pins.match(top,75,64,67);});
    top.C=960000;pins.match(top,75,64,67);
    top.fan=2;
    reject("wrong fanout in partial carry",[&]{pins.match(top,75,64,67);});
    Advance c(Cell{{970,975},false});c.fan=2;
    auto g=c.guard();
    Box w{{0,0},{0,0},c.wire(),c.mid()};
    auto q=c.initial({w.a,w.b,{0,0},{0,0}});
    auto n=q;c.run(w,n,4000);
    c.accept(w,q,n,4000);
    auto wrong=n;wrong[0]=q[0];
    reject("no output charging",[&]{c.accept(w,q,wrong,4000);});
    reject("bad time scale",[&]{c.accept(w,q,n,8000);});
    reject("zero duration",[&]{c.accept(w,q,n,0);});
    reject("missing grid region",[&]{tab[2]->get({-241,100},w.a,w.x);});
    reject("empty gate rectangle",[&]{tab[2]->get(w.y,{40,39},w.x);});
    reject("outside ceiling",[&]{auto k=g;k[0]++;c.accept(w,q,k,4000);});
}
