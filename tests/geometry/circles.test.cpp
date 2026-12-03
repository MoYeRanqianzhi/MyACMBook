#include "../prelude.h"
#include "../../code/geometry/lines.cpp"
#include "../../code/geometry/circles.cpp"
int main() {
    assert(!circleHit({{},2},{{},2}));
    mt19937 g(321);
    for(int i=0;i<2000;i++) {
        D v(int(g()%17)-8,int(g()%17)-8); int a=1+g()%12,b=1+g()%12;
        if(v==D{} && a==b) continue;
        auto p=circleHit({{},R(a)},{v,R(b)}).value();
        int d=lround(norm(v));
        int n=d>(a+b)*(a+b) || d<(a-b)*(a-b) ? 0 : d==(a+b)*(a+b) || d==(a-b)*(a-b) ? 1 : 2;
        assert(sz(p)==n);
        for(D q:p) assert(abs(abs(q)-a)<eps && abs(abs(q-v)-b)<eps);
        D dir(1,int(g()%9)-4);
        auto h=circleLine({{},R(a)},v,v+dir);
        ll z=ll(det(dir,v))*ll(det(dir,v))-a*a*ll(norm(dir));
        assert(sz(h)==(z>0 ? 0 : z==0 ? 1 : 2));
        for(D q:h) assert(abs(abs(q)-a)<eps && lineDist(v,v+dir,q)<eps);
    }
}
