#include "flow.hpp"
#include <fstream>
static void pairout(std::ofstream& f,R a){ f<<" "<<a.a<<" "<<a.b; }
int main(int argc,char**argv){
    int k=-1;
    try{
        environment();
        check(argc==9||argc==10||argc==12,"y z oneThirdTime radiusY radiusZ steps dv dt [output [V T]]");
        Problem p{{sec,atof(argv[1]),atof(argv[2])},atof(argv[3]),atof(argv[4]),atof(argv[5]),
                    atof(argv[7]),atof(argv[8]),atoi(argv[6]),argc==9};
        if(argc==12){p.rail=atof(argv[10]);p.temp=atof(argv[11]);}
        check(p.radius1>0 && p.radius2>0 && p.dv>=0 && p.dt>=0,"box parameters");
        std::cout<<std::setprecision(16)<<"center "<<p.x<<" H "<<p.H<<" steps "<<p.n
                 <<" radii "<<p.radius1<<" "<<p.radius2<<" "<<p.dv<<" "<<p.dt<<"\n";
        std::cerr<<std::setprecision(10);
        Certify solver(p);
        Map m;
        try{m=solver.run();}
        catch(...){k=solver.index;throw;}
        std::cout<<"time residual "<<m.error<<" tx "<<m.tx<<" tp "<<m.tp[0]<<" "<<m.tp[1]<<"\n";
        Box image=deviations(m.dy,solver.dx,solver.dv,solver.dt);
        for(int i=1;i<3;i++)
            std::cout<<"row "<<i<<" residual "<<m.dy.err[i]<<" dx "<<m.dy.L[i][1]<<" "<<m.dy.L[i][2]
                     <<" dp "<<m.dy.W[0][i]<<" "<<m.dy.W[1][i]<<" image "<<image[i]<<"\n";
        if(argc>=10){
            std::ofstream f(argv[9]);f<<std::hexfloat;
            f<<p.rail<<" "<<p.temp<<" "<<sec<<" "<<p.x[1]<<" "<<p.x[2]<<" "<<p.H<<" "
             <<p.radius1<<" "<<p.radius2<<" "<<p.dv<<" "<<p.dt<<"\n";
            pairout(f,m.error);
            pairout(f,m.tx[1]);pairout(f,m.tx[2]);pairout(f,m.tp[0]);pairout(f,m.tp[1]);f<<"\n";
            for(int i=1;i<=2;i++){
                pairout(f,m.dy.err[i]);
                pairout(f,m.dy.L[i][1]);pairout(f,m.dy.L[i][2]);
                pairout(f,m.dy.W[0][i]);pairout(f,m.dy.W[1][i]);f<<"\n";
            }
            f.close();check(f.good(),"write");
        }
        // A printed enclosure alone is not acceptance. Use finish.py.
        return 0;
    }catch(Failure e){std::cerr<<"rejected at "<<k<<" "<<e.reason<<"\n";}
    catch(Split){std::cerr<<"interval domain failure at "<<k<<"\n";}
    return 1;
}
