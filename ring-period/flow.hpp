#pragma once
#include "series.hpp"
#include "net.hpp"
#include <vector>
using Box=V<R>;
using Matrix=M<R>;
inline std::ostream& operator<<(std::ostream& o,Box a){
    return o<<"("<<a[0]<<","<<a[1]<<","<<a[2]<<")";
}
inline Box embed(Vec x){return {R(x[0]),R(x[1]),R(x[2])};}
inline Box hull(Box x,Box y){for(int i=0;i<3;i++)x[i]=join(x[i],y[i]);return x;}
inline bool interior(Box x,Box y){
    for(int i=0;i<3;i++)if(!inside(x[i],y[i]))return false;
    return true;
}
inline Vec midpoint(Box x){return {mid(x[0]),mid(x[1]),mid(x[2])};}
inline double norm(Box x){return max({mag(x[0]),mag(x[1]),mag(x[2])});}
inline R opnorm(Matrix x){
    double a=0;
    for(auto row:x)a=max(a,hi(R(mag(row[0]))+mag(row[1])+mag(row[2])));
    return R(0,a);
}
inline Matrix product(const Matrix& a,const Matrix& b){
    Matrix z{};
    for(int i=0;i<3;i++)for(int j=0;j<3;j++)for(int k=0;k<3;k++)
        z[i][j]=z[i][j]+a[i][k]*b[k][j];
    return z;
}
inline Matrix plus(Matrix a,const Matrix& b){
    for(int i=0;i<3;i++)a[i]=a[i]+b[i];
    return a;
}
inline Matrix scale(Matrix a,R x){for(auto& row:a)row=row*x;return a;}
inline Matrix eye(){
    Matrix a{};
    for(int i=0;i<3;i++)a[i][i]=1;
    return a;
}
inline Grad axis(R v,int k){Grad x(v);x[k+1]=1;return x;}
struct Derivatives{
    Matrix qv{},fv{},B{};
    Box f{},qp[2]{},fp[2]{},speed{};
    Derivatives()=default;
    Derivatives(const Ring<Grad>& ring,Box x){
        auto r=ring({axis(x[0],0),axis(x[1],1),axis(x[2],2)});
        for(int i=0;i<3;i++){
            f[i]=r.f[i][0];
            for(int k=0;k<3;k++){
                qv[i][k]=r.q[i][1+k];
                fv[i][k]=r.f[i][1+k];
            }
            for(int k=0;k<2;k++){
                qp[k][i]=r.q[i][4+k];fp[k][i]=r.f[i][4+k];
            }
        }
        B=inverse(qv);
        speed=apply3(B,f);
    }
};
// Affine on a charge variation, homogeneous in parameter increments.
// The last column "err" encloses error relative to the computed centers.
struct Transport{
    Matrix L=eye();
    Box W[2]{},err{};
    friend Transport operator*(const Transport& b,const Transport& a){
        Transport z;
        z.L=product(b.L,a.L);
        for(int k=0;k<2;k++)z.W[k]=apply3(b.L,a.W[k])+b.W[k];
        z.err=apply3(b.L,a.err)+b.err;
        return z;
    }
};
inline Transport step(const Derivatives& d,R h){
    Matrix J=product(d.fv,d.B),a=scale(J,h);
    // K encloses I + h J/2! + (h J)^2 /3! + ... even for time-
    // varying coefficients, by independent interval products.
    Matrix K=eye(),P=eye();
    R r=opnorm(a),t=1;
    check(hi(r)<.5,"shorter step needed");
    for(int i=2;i<=6;i++){
        P=scale(product(P,a),R(1)/i);
        t=t*r/i;
        K=plus(K,P);
    }
    double tail=hi(t*r/7/(1-r/8));
    for(auto& row:K)for(auto& u:row)u=u+sym(tail);
    Transport z;
    z.L=plus(eye(),product(K,a));
    for(int k=0;k<2;k++)
        z.W[k]=apply3(K,d.fp[k]-apply3(J,d.qp[k]))*h;
    return z;
}
// Balanced interval products for every prefix.
struct History{
    std::vector<std::pair<int,Transport>> parts;
    void add(Transport a){
        int n=1;
        while(!parts.empty() && parts.back().first==n){
            a=a*parts.back().second;
            n*=2;parts.pop_back();
        }
        parts.push_back({n,a});
    }
    Transport all()const{
        Transport z;
        for(const auto& p:parts)z=p.second*z;
        return z;
    }
};
inline Transport voltage(const Derivatives& d,Transport z){
    z.L=product(d.B,z.L);
    for(int k=0;k<2;k++)z.W[k]=apply3(d.B,z.W[k]-d.qp[k]);
    z.err=apply3(d.B,z.err);
    return z;
}
inline Box deviations(const Transport& z,Box dx,R dv,R dt){
    return z.err+apply3(z.L,dx)+z.W[0]*dv+z.W[1]*dt;
}
// At coefficient k of Q the only dependence on v[k] is Q_v v[k].
// Evaluate with that slot zero, and solve the linear equation.
template<int N> struct Taylor {
    using S=Series<N>;
    const Ring<S> ring;
    Taylor(double v,double t):ring(S(v),S(t)){}
    Box advance(Box x,const Derivatives& d,R h,int last,bool remainder)const{
        V<S> u{x[0],x[1],x[2]};
        Box y{};
        for(int k=1;k<=last;k++){
            Box z=d.speed;
            if(k>1){
                auto r=ring(u);
                for(int i=0;i<3;i++)z[i]=r.f[i][k-1]/k-r.q[i][k];
                z=apply3(d.B,z);
            }
            for(int i=0;i<3;i++)u[i][k]=z[i];
        }
        for(int i=0;i<3;i++){
            y[i]=u[i][last];
            for(int k=last-1;k>=0;k--)y[i]=y[i]*h+(remainder?R(0):u[i][k]);
        }
        return y;
    }
};
inline Box expand(Box x,double r){
    for(auto& v:x)v=v+sym(r);
    return x;
}
struct Tube{
    Box x;
    Derivatives d;
};
inline Tube tube(const Ring<Grad>& g,Box ini,Box proposal,R times){
    for(int i=0;i<8;i++){
        Derivatives d(g,proposal);
        Box y=ini+d.speed*times;
        if(interior(y,proposal))return {proposal,d};
        proposal=expand(hull(proposal,y),norm(y-ini)*.08+1e-12);
    }
    throw Failure{"Picard enclosure"};
}
struct Map{
    Transport dy;
    Box tx;
    R tp[2],error;
};
struct Problem{
    Vec x;
    double H;
    double radius1,radius2,dv,dt;
    int n;
    bool debug=false;
    double rail=supply,temp=temperature;
    double launchRadius=0;
};
struct Certify{
    Problem p;
    Box dx;
    R dv,dt;
    Ring<Grad> g0,g;
    Derivatives init;
    Taylor<3> tay3;
    Taylor<4> tay4;
    History history;
    double minV=1,maxV=0,maxErr=0,peak=0;
    int index=0;
    Certify(Problem a):p(a),dx{sym(a.launchRadius),sym(a.radius1),sym(a.radius2)},dv(sym(a.dv)),dt(sym(a.dt)),
        g0(axis(a.rail,3),axis(a.temp,4)),g(axis(a.rail+dv,3),axis(a.temp+dt,4)),
        init(g,embed(a.x)+dx),tay3(a.rail,a.temp),tay4(a.rail,a.temp){
        check((a.x[0]==sec || a.launchRadius>0) && a.H>0 && a.n>0,"initial data");
    }
    Transport initial()const{
        Transport z;z.L=init.qv;
        for(int k=0;k<2;k++)z.W[k]=init.qp[k];
        return z;
    }
    void observe(Tube t){
        for(R v:t.x){
            minV=min(minV,v.a);maxV=max(maxV,v.b);
        }
        check(t.x[0].a>sec || t.d.speed[0].a>0,"extra first crossing");
        check(t.x[1].a>sec || t.x[1].b<sec || t.d.speed[1].b<0,"middle crossing");
        check(t.x[2].b<sec || t.d.speed[2].a>0,"extra last crossing");
    }
    Map run(){
        Box c=embed(p.x),at=c+dx;
        check(at[1].a>sec && at[2].b<sec,"orientation");
        R h=R(p.H)/p.n;
        Box previous=init.speed;
        Transport flow=initial();
        for(index=0;index<p.n;index++){
            R posTime(0,h.b);
            Box begin=hull(at,c);
            Box guess=expand(begin+previous*posTime,hi(h*norm(previous))*.08+1e-11);
            Tube t=tube(g,begin,guess,posTime);
            observe(t);
            previous=t.d.speed;
            Derivatives dc(g0,c);
            Box loc=tay3.advance(c,dc,h,3,false)+tay4.advance(t.x,t.d,h,4,true);
            Box next=embed(midpoint(loc));
            check(interior(loc,t.x),"local Taylor step outside");
            Transport z=step(t.d,h);
            z.err=apply3(t.d.qv,loc-next);
            history.add(z);
            flow=history.all()*initial();
            Transport end=voltage(t.d,flow);
            Box delta=deviations(end,dx,dv,dt);
            c=next;
            at=c+delta;
            peak=max(peak,norm(delta));maxErr=max(maxErr,norm(end.err));
            if(p.debug && (index%max(1,p.n/8)==0 || index==p.n-1))
                std::cerr<<"step "<<index<<" "<<midpoint(c)<<" spread "<<norm(delta)
                         <<" err "<<norm(end.err)<<" speed "<<previous<<"\n";
        }
        // Enclose the crossing on either side of H.
        auto base=at;
        above(previous[2],0,"end velocity");
        double w=hi(R(mag(base[2]-sec))/previous[2])*1.4+1e-9;
        check(w>0 && hi(10*R(w))<p.H,"wide crossing window");
        R window=sym(w);
        Tube t=tube(g,hull(base,c),expand(hull(base,c)+previous*window,1e-9),window);
        check(t.x[0].a>sec && t.x[1].b<sec,"end orientation");
        above(t.d.speed[2],0,"event velocity");
        R tau=(sec-base[2])/t.d.speed[2];
        check(inside(tau,window),"crossing time");
        Transport end=voltage(t.d,step(t.d,tau)*flow);
        Map out{};
        Box speed=t.d.speed;
        // Center event error uses the nominal trajectory at H.
        // Re-evaluate the inverse on the end box including c.
        Box offset=apply3(t.d.B,flow.err);
        out.error=(sec-c[2]-offset[2])/speed[2];
        for(int k=0;k<3;k++)out.tx[k]=-end.L[2][k]/speed[2];
        for(int k=0;k<2;k++)out.tp[k]=-end.W[k][2]/speed[2];
        for(int j=0;j<2;j++){
            out.dy.err[j+1]=c[j]-p.x[j+1]+offset[j]+speed[j]*out.error;
            for(int k=0;k<3;k++)out.dy.L[j+1][k]=end.L[j][k]+speed[j]*out.tx[k];
            for(int k=0;k<2;k++)out.dy.W[k][j+1]=end.W[k][j]+speed[j]*out.tp[k];
        }
        std::cout<<"volts "<<R(minV,maxV)<<" peak displacement "<<peak
                 <<" max center error "<<maxErr<<" window "<<window<<" hit offset "<<tau<<"\n";
        return out;
    }
};
