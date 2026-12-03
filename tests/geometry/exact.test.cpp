#include "../prelude.h"
#include "../../code/geometry/geo.cpp"
#include "../../code/geometry/exact.cpp"

int main() {
    mt19937 g(326);
    auto pt = [&]() -> Pt { return {int(g()%11)-5, int(g()%11)-5}; };
    for (int i = 0; i < 3000; i++) {
        Pt a=pt(), b=pt(), c=pt(), d=pt();
        // 两条线段在 x、y 轴和两条法向量上的投影有无分离轴。
        bool ok = true;
        for (Pt u : vector<Pt>{{1,0},{0,1},{a.y-b.y,b.x-a.x},{c.y-d.y,d.x-c.x}}) {
            ll x=dot(u,a), y=dot(u,b), z=dot(u,c), w=dot(u,d);
            ok &= max(min(x,y),min(z,w)) <= min(max(x,y),max(z,w));
        }
        assert(meet(a,b,c,d) == ok);
        auto angle = [](Pt p) {
            if (p == Pt{}) return -1.L;
            auto t=atan2l(p.y,p.x); return t < 0 ? t+2*acosl(-1) : t;
        };
        bool less = abs(angle(a)-angle(b)) < 1e-12 ? normI(a)<normI(b) : angle(a)<angle(b);
        assert(polarLess(a,b) == less);
        assert((angleKey(a) < angleKey(b)) == less);
    }
    ll t=1000000000000;
    assert(side({-t,-t},{t,-t},{0,t}) == 1);
}
