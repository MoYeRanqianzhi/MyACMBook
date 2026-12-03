#include "../prelude.h"
#include "../../code/geometry/geo.cpp"

int main() {
    mt19937 gen(20251030);
    for (int r = 0; r < 300; r++) {
        vector<Pt> p(gen() % 25);
        for (auto& q : p) q = {ll(gen() % 11) - 5, ll(gen() % 11) - 5};
        sort(p.begin(), p.end());
        p.erase(unique(p.begin(), p.end()), p.end());
        vector<Pt> want;
        if (!p.empty()) {
            // 每次枚举下一顶点，选使所有点留在左侧的最远点。
            Pt u = p.front();
            do {
                want.push_back(u);
                Pt v = u;
                for (Pt w : p) {
                    ll turn = cross(u, v, w);
                    if (turn < 0 || (turn == 0 && dot(w-u, w-u) > dot(v-u, v-u))) v = w;
                }
                u = v;
                assert(want.size() <= p.size());
            } while (!(u == p.front()));
        }
        auto got = convexHull(p);
        assert(got == want);
        ll area = 0;
        for (size_t i = 1; i + 1 < want.size(); i++) area += cross(want[0], want[i], want[i + 1]);
        assert(area2(got) == area);
    }
    assert(area2({{0, 0}, {1000000000, 0}, {0, 1000000000}}) == 1000000000000000000LL);
}
