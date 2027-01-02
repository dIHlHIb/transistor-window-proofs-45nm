#include "numeric.hpp"
// Approximate center and transit, untrusted and not needed in replay.
int main(int argc,char**argv){
    if(argc<4)return 1;
    Reference ref(argc>5?atof(argv[5]):supply,argc>6?atof(argv[6]):temperature);
    Vec u={atof(argv[1]),atof(argv[2]),atof(argv[3])};
    int n=argc>4?atoi(argv[4]):256;
    auto defect=[&](Vec a){
        Vec x={sec,a[0],a[1]};
        for(int i=0;i<n;i++)x=rk4(ref,x,a[2]/n);
        return x-Vec{a[0],a[1],sec};
    };
    for(int iter=0;iter<5;iter++){
        Mat A;
        for(int i=0;i<3;i++){
            Vec du{};du[i]=i==2?u[2]*1e-5:1e-6;
            Vec col=(defect(u+du)-defect(u-du))*(.5/du[i]);
            for(int j=0;j<3;j++)A[j][i]=col[j];
        }
        Vec e=defect(u);
        std::cout<<std::setprecision(16)<<"candidate "<<u<<" norm "<<norm(e)<<"\n";
        if(norm(e)<1e-12)break;
        // Flip a row if needed for the helper's determinant convention.
        try{u=u-apply3(inverse(A),e);}
        catch(Failure){A[2]=A[2]*(-1);e[2]=-e[2];u=u-apply3(inverse(A),e);}
    }
}
