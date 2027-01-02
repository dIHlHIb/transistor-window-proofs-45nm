// Additional result. From a three-dimensional launch box to the
// contracting section. Intermediate centers need not lie on the cycle.
#include "flow.hpp"
#include "numeric.hpp"
#include <fstream>
static double estimate(Vec x){
    Reference ref(supply,temperature);
    double h=750;
    for(int i=0;i<1000;i++){
        Vec y=rk4(ref,x,h);
        if(y[2]>=sec && x[2]<sec)
            return (i+(sec-x[2])/(y[2]-x[2]))*h;
        x=y;
    }
    throw Failure{"proposal"};
}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    environment();
    std::ifstream file(argv[1]);
    std::string name;
    Problem f{};
    f.x[0]=sec;
    file>>name>>f.x[1]>>f.x[2]>>f.H>>f.radius1>>f.radius2>>f.n>>f.dv>>f.dt>>f.rail>>f.temp;
    check(file.good() && name=="family" && f.rail==supply && f.temp==temperature,"family case");
    Problem p=f;
    p.x={.075,.130,.003};
    p.launchRadius=10.001e-6;
    p.radius1=20.001e-6;
    p.radius2=10.001e-6;
    R elapsed=0;
    std::cout<<std::setprecision(16);
    for(int j=1;j<=7;j++){
        try{
            p.H=estimate(p.x);
            Certify sol(p);
            std::cout<<"start "<<j<<" "<<embed(p.x)+sol.dx<<" H "<<p.H<<"\n";
            Map m;
            try{m=sol.run();}
            catch(...){std::cerr<<"step "<<sol.index<<"\n";throw;}
            Box y=embed(p.x)+deviations(m.dy,sol.dx,sol.dv,sol.dt);
            y[0]=sec;
            R tm=p.H+m.error+m.tp[0]*sol.dv+m.tp[1]*sol.dt;
            for(int i=0;i<3;i++)tm=tm+m.tx[i]*sol.dx[i];
            elapsed=elapsed+tm;
            std::cout<<"arrive "<<y<<" total ps "<<elapsed<<"\n";
            if(mag(y[1]-f.x[1])<f.radius1 && mag(y[2]-f.x[2])<f.radius2){
                std::cout<<"entered at event "<<j<<"\n";
                return 0;
            }
            p.launchRadius=0;
            p.x=midpoint(y);
            p.radius1=mag(y[1]-p.x[1]);
            p.radius2=mag(y[2]-p.x[2]);
        }catch(Failure e){std::cerr<<e.reason<<"\n";return 1;}
        catch(Split){std::cerr<<"interval domain error\n";return 1;}
    }
    return 1;
}
