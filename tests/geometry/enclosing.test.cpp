#include "../prelude.h"
#include "../../code/geometry/lines.cpp"
#include "../../code/geometry/circles.cpp"
#include "../../code/geometry/enclosing.cpp"
int main() {
    mt19937 g(432), perm(98);
    for(int t=0;t<900;t++) {
        vector<D> p(g()%10);
        for(auto& q:p) q=D(int(g()%11)-5,t%4 ? int(g()%11)-5 : 2);
        auto c=enclosing(p,perm);
        R best=p.empty()?0:1e10L;
        auto test=[&](D o){R r=0;for(auto q:p) r=max(r,abs(q-o));best=min(best,r);};
        for(auto a:p) for(auto b:p) {
            test((a+b)/R(2));
            for(auto d:p) {
                if(d==a || b==a) continue;
                auto o=lineHit((a+b)/R(2),D(0,1)*(b-a),(a+d)/R(2),D(0,1)*(d-a));
                if(o) test(*o);
            }
        }
        for(auto q:p) assert(abs(q-c.o)<c.r+1e-10L);
        assert(abs(c.r-best)<1e-10L);
    }
}
