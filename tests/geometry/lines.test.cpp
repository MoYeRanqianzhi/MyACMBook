#include "../prelude.h"
#include "../../code/geometry/lines.cpp"
#include "../../code/geometry/geo.cpp"
int main() {
    mt19937 g(331); auto val=[&](){return int(g()%21)-10;};
    for (int i=0; i<3000; i++) {
        Pt a{val(),val()}, b{val(),val()}, p{val(),val()}, v{val(),val()};
        auto cv=[](Pt q){return D(q.x,q.y);};
        D A=cv(a), B=cv(b), P=cv(p), V=cv(v);
        ll z=cross(a,b,p);
        assert(sgn(det(B-A,P-A)) == (z>0)-(z<0));
        assert(abs(rotateBy(B-A,acosl(-1)/2) - D(a.y-b.y,b.x-a.x)) < eps);
        if (a==b) {assert(segDist(A,B,P)==abs(P-A)); continue;}
        R d=abs(R(z))/abs(B-A);
        assert(abs(lineDist(A,B,P)-d)<eps);
        if (dot(p-a,b-a)<0 || dot(p-b,a-b)<0) d=min(abs(P-A),abs(P-B));
        assert(abs(segDist(A,B,P)-d)<eps);
        if (v==Pt{}) continue;
        auto q=lineHit(A,B-A,P,V);
        assert(bool(q)==bool(cross(b-a,v)));
        if(q) assert(lineDist(A,B,*q)<1e-10L && lineDist(P,P+V,*q)<1e-10L);
    }
}
