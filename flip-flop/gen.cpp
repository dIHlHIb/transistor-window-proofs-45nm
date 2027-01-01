// Untrusted proposer. A successful independent replay is required.
#include "net.hpp"
constexpr int startT=-62000;
Box launch;
A k;
int tick;
void outer(){
    Branch b;
    launch.g={highV,highV,highV,highV,highV,highV,0,0,0,0,0,0};
    for(auto v:off)b.put(v);
    for(int j=0;j<12;j++){
        k[j]=save(b,[&]{return launch.charge(j,launch.g[j]);})+10;
        b.put(k[j]);
    }
    for(int j=12;j<QMAX;j++){
      auto [a,d]=pairs[j-12];k[j]=k[a]+k[d];
    }
    if(!verify(b.uses)){outer();return;}
    emit(-100000,0,b);
}
Box fit(Box x,A peak,Branch* plan){
    for(int r=0;r<20;r++){
        Box g=x;
        for(int i=0;i<12;i++)g.g[i]=max(g.g[i],launch.g[i]);
        bool ok=true;
        for(int j=0;j<12;j++){
            int y=g.upper(j,peak[j]);
            if(y==g.g[j]){
                while(true){
                    Box tmp=g;tmp.g[j]=max(y,tmp.g[j]);int d=peak[j]+tmp.charge(opp(j),-y);
                    if(d<0)break;
                    y+=d/(cm[j%6]+cp[j%6])+2;
                    if(y>=(j>=6?555:highV+555)){fprintf(stderr,"j %d y %d peak %d d %d prior %d sec %.2f boxes %lld\n",j,y,peak[j],d,g.g[j],double(clock())/CLOCKS_PER_SEC,boxes);throw runtime_error("wall");}
                }
            }
            if(r>0 && y<=x.g[j] && g.charge(opp(j),-x.g[j])>=-peak[j])y=x.g[j]+1;
            if(y>x.g[j]){
                x.g[j]=y+1;ok=false;
            }else if(r==0&&!plan)x.g[j]=y;
        }
        if(!ok||r==0)continue;
        if(plan){
            for(int j=0;j<12;j++){
                int v=save(*plan,[&]{return g.charge(opp(j),-x.g[j]);});
                if(v>=-peak[j])throw runtime_error("outer");
                plan->put(x.g[j]);
            }
        }
        return x;
    }
    throw runtime_error("fit");
}
void solve(){
    bool idle=(tick==-100000 && step==38000);
    A n=k,peak=k;
    Box x=launch;
    for(int r=0;r<130;r++){
        x=fit(x,peak,nullptr);
        bool ok=true;
        for(int i=0;i<QMAX;i++){
            int z=(idle?n[i]:min(k[i],n[i]))-1;
            int goal=-ceiling(int64_t(k[i]-n[i])*1000,step);
            if(idle)goal=0;
            int rate=check(x,peak,i,z,r==0&&!idle?-E:goal,nullptr);
            int val=rate==-E?n[i]:k[i]+ceiling(int64_t(rate)*step,1000);
            if(idle)val=rate<=0?n[i]:n[i]+max(12000,rate*12/10);
            if(i>=12){
                auto [a,b]=pairs[i-12];val=min(val,n[a]+n[b]);
            }
            if(val>n[i]||r==0){
                if(r==0&&val<n[i])val+=(k[i]-val)/100;
                if(r>=2&&!idle)val+=1+(val-n[i])/8;
                n[i]=val;ok=false;
            }
            peak[i]=max(n[i],k[i]);
            if(i>=12){
               auto [a,b]=pairs[i-12];
               if(n[i]>=n[a]+n[b])peak[i]=peak[a]+peak[b];
            }
        }
        if(!ok)continue;
        Branch b;
        x=fit(x,peak,&b);
        for(int i=0;i<QMAX;i++)b.put(n[i]);
        for(int i=0;i<QMAX;i++){
            if(i>=12){
                auto [u,v]=pairs[i-12];
                if(n[i]>=n[u]+n[v])continue;
            }
            int z=(idle?n[i]:min(k[i],n[i]))-1;
            int goal=-ceiling(int64_t(k[i]-n[i])*1000,step);
            if(idle)goal=0;
            int rate=check(x,peak,i,z,goal,&b);
            if(rate>goal){ok=false;break;}
        }
        if(!ok)continue;
        if(!verify(b.uses))continue;
        emit(tick,step,b);
        if(tick%5000==0||tick>=90000){
            printf("%d %d r%d",tick,step,r);
            for(auto y:x.g)printf(" %d",y);
            printf(" calls %zu boxes %lld retry %d sec %.2f\n",known.size(),boxes,repairs,double(clock())/CLOCKS_PER_SEC);
            fflush(stdout);
        }
        launch=x;k=n;
        return;
    }
    throw runtime_error("iteration");
}
extern "C" int generate(int argc,const char**argv){
 if(argc!=14)return 1;
 bit=atoi(argv[1]);V=atoi(argv[2]);highV=atoi(argv[3]);TL=atoi(argv[4]);TH=atoi(argv[5]);
 step=atoi(argv[6]);eps=atoi(argv[7]);eqp=atoi(argv[8]);level=atoi(argv[9]);
 gateparts=atoi(argv[10]);trial=string(argv[11])=="guess";int stop=atoi(argv[12]);
 int base=step; int idleStep=gateparts>=10?38000:gateparts==5?2000:1000; init();
 out=fopen(argv[13],"w");if(!out)return 1;
 fprintf(out,"%d %d %d %d %d\n",bit,V,highV,TL,TH);
 try{
 outer();
 for(tick=-100000;tick<stop;tick+=step){
    if(filesystem::space(".").available<5000000000LL)throw runtime_error("disk");
    step=base;
    if(tick<startT)step=idleStep;
    if(tick>=-6000 && tick<12000)step=min(step,500);
    for(int edge:{startT,-6000,6000,12000,90000,94000,100000})
        if(edge>tick)step=min(step,edge-tick);
    int e=clamp(tick+6000,0,12000);if(tick>=94000)e=106000-tick;
    dtc=(tick>=-6000&&tick<6000)||tick>=94000?step:0;
    en=e-(tick>=94000?step:0);fixedD=tick>=startT&&tick<6000;
    solve();
 }
 }catch(exception const& e){fclose(out);fprintf(stderr,"unresolved %s at %d\n",e.what(),tick);return 2;}
 fclose(out);
 fprintf(stderr,"finished at %d, calls %zu boxes %lld retry %d sec %.2f\n",tick,known.size(),boxes,repairs,double(clock())/CLOCKS_PER_SEC);
 return 0;
}
