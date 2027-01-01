// Independent trajectory check for the prefix example. Use the exported
// capacitor and MOS rows directly. All 1,073 dynamic nodes move together.
#define TABLE
#include "sim.cpp"
int main(int argc,char **argv){
    require(argc==2,"treefloat dt");int dt=stoi(argv[1]);
    require(dt==2||dt==4,"step");
    ifstream in("tree.net");string line,key;
    int n;
    getline(in,line);
    in>>key>>n;
    require(key=="gates"&&n==694,"tree");
    Sim sim;sim.reset(5000);
    vector<int> old(5000,-1),final(5000,-1);
    old[64]=final[64]=0;
    for(int i=0;i<32;i++){
        old[2*i]=(0xfffffffeu>>i)&1;old[2*i+1]=0;
        final[2*i]=1;final[2*i+1]=i==0;
        sim.v[2*i]=old[2*i]*vdd;
    }
    int mid=0;
    vector<int> owner,internal;
    vector<double> shift(5000);
    for(int i=0;i<n;i++){
        int y,a,b,f;char op;
        in>>y>>op>>a>>b>>f;mid=max(mid,y);
        require(old.at(a)>=0&&(b==-1||old.at(b)>=0),"source");
        old.at(y)=!(old[a]&&(b==-1||old[b]));
        final.at(y)=!(final[a]&&(b==-1||final[b]));
        shift[y]=.025*(final[y]-old[y]);sim.v[y]=vdd*old[y];
        for(int j=0;j<(op=='I'?2:4);j++)owner.push_back(y);
        if(op=='N')internal.push_back(old[a]&&!old[b]);
    }
    for(int x:internal)sim.v.at(++mid)=vdd*x;
    in>>key;require(key=="outputs","outputs");
    int y=0,sum=0;
    for(int j=0;j<33;j++){in>>y;if(j==31)sum=y;}
    require(sum==1445&&old[sum]==1&&final[sum]==0,"sum");
    getline(in,line);getline(in,line);
    in>>key>>n;require(key=="caps"&&n==1073,"caps");
    for(int j=0;j<n;j++){
        int i,c;in>>i>>c;
        sim.nodes.push_back(i);sim.cap.at(i)=c;
    }
    getline(in,line);getline(in,line);
    in>>key>>n;require(key=="mos"&&n==2146&&owner.size()==2146,"MOS");
    for(int j=0;j<n;j++){
        char p;int d,g;string s;
        in>>p>>d>>g>>s;
        sim.fet(p=='P',d,g,s=="VDD"?-1:stoi(s),shift.at(owner.at(j)));
    }
    auto q=sim.stamp();
    cout<<fixed<<setprecision(6);
    double half=0,low=0;
    for(int t=dt;t<=20000;t+=dt){
        double prev=sim.v[sum];
        sim.v[0]=sim.v[1]=vdd*min(1.,t/8000.);
        sim.next(q,dt);
        double v=sim.v[sum];
        auto cross=[&](double r){return t-dt+dt*(r*vdd-prev)/(v-prev);};
        if(t%2000==0)cout<<"ps "<<t<<" volts "<<v<<endl;
        if(v<=.5*vdd&&!half)half=cross(.5);
        if(v<=.3*vdd&&!low)low=cross(.3);
    }
    cout<<"sum31 dt "<<dt<<" half "<<half<<" low "<<low<<endl;
    require(half>=13008&&low>=13112&&low<=18144,"enclosure");
}
