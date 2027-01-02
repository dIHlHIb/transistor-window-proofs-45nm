#include "flow.hpp"
#include <fstream>
#include <iomanip>
int main(int argc,char** argv){
    if(argc!=2)return 1;
    environment();
    std::cout<<std::setprecision(16)<<"ALTERNATE GRID\n";
    std::ifstream file(argv[1]);
    std::string name;
    Problem f{};
    f.x[0]=sec;
    file>>name>>f.x[1]>>f.x[2]>>f.H>>f.radius1>>f.radius2>>f.n>>f.dv>>f.dt>>f.rail>>f.temp;
    check(file.good() && name=="family","case");
    f.n=1457;
    Certify c(f);
    auto m=c.run();
    std::cout<<"non-dyadic grid time residual "<<m.error<<" dy "<<m.dy.err<<"\n";
    check(inside(R(0),m.error) && inside(R(0),m.dy.err[1]) && inside(R(0),m.dy.err[2]),"center mismatch");
    auto y=deviations(m.dy,c.dx,c.dv,c.dt);
    check(mag(y[1])<f.radius1&&mag(y[2])<f.radius2,"alternate image");
    std::cout<<"alternate image "<<y<<"\n";
    auto reject=[](Problem bad){
        try{ Certify(bad).run(); }
        catch(Failure){return;}
        catch(Split){return;}
        throw Failure{"bad case accepted"};
    };
    f.n=8;reject(f);std::cout<<"rejected coarse grid\n";
    f.n=2048;f.x[2]=0;reject(f);std::cout<<"rejected source exchange\n";
    return 0;
}
