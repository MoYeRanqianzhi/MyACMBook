#include "../prelude.h"
#include "../../code/geometry/lines.cpp"
#include "../../code/geometry/plane.cpp"
int main() {
    mt19937 g(93); auto v=[&]()->V3{return {R(g()%11),R(g()%11),R(g()%11)};};
    for(int t=0;t<1000;t++) {
        V3 a=v(), b=v(), c=v(); auto p=plane(a,b,c);
        if(!p) {assert(dot3(cross3(b-a,c-a),cross3(b-a,c-a))==0);continue;}
        assert(p->distance(a)<eps && p->distance(b)<eps && p->distance(c)<eps);
        V3 n=p->n;
        assert(abs(p->distance({a.x+n.x,a.y+n.y,a.z+n.z})-sqrtl(dot3(n,n)))<eps);
    }
    assert(!plane({},{1,1,1},{2,2,2}));
}
