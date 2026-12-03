#include "../prelude.h"
#include "../../code/geometry/geo.cpp"
#include "../../code/geometry/calipers.cpp"
int main() {
    mt19937 g(632);
    for(int t=0;t<600;t++) {
        vector<Pt> p(g()%31);
        for(auto& q:p) q={int(g()%21)-10,int(g()%21)-10};
        auto h=convexHull(p);
        auto [d,w]=calipers(h); ll diam=0;
        for(Pt a:p) for(Pt b:p) diam=max(diam,dot(a-b,a-b));
        assert(d==diam);
        long double want=h.size()>2 ? 1e10 : 0;
        for(int i=0;i<sz(h) && sz(h)>2;i++) {
            Pt a=h[i], b=h[(i+1)%sz(h)]; ll high=0;
            for(Pt q:p) high=max(high,cross(a,b,q));
            want=min(want, high / sqrtl(dot(a-b,a-b)));
        }
        assert(abs(want-w)<1e-12);
    }
}
