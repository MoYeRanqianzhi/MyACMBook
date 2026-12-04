#include "../prelude.h"
#include "../../code/geometry/geo.cpp"
#include "../../code/geometry/exact.cpp"
#include "../../code/geometry/locate.cpp"
#include "../../code/geometry/convex-locate.cpp"

int main() {
    mt19937 rng(13162);
    for (int rep=0;rep<500;++rep) {
        vector<Pt> p(rng()%22);for (auto& [x,y]:p) x=int(rng()%13)-6,y=int(rng()%13)-6;
        auto h=convexHull(p);
        if (!h.empty()) rotate(h.begin(),h.begin()+rng()%sz(h),h.end());
        for (int x=-7;x<=7;++x) for (int y=-7;y<=7;++y)
            assert(convexLocate(h,{x,y})==locate(h,{x,y}));
    }
    ll m=4000000000LL;
    vector<Pt> h{{0,0},{m,0},{m,m},{0,m}};
    assert(convexLocate(h,{m/2,3*m/4})==1);
    assert(convexLocate(h,{m/2,m/2})==1 && convexLocate(h,{m,m/2})==0);
}
