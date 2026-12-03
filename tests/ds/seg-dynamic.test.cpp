#include "../prelude.h"
#include "../../code/ds/seg-dynamic.cpp"

int main() {
    mt19937_64 rng(20251203);
    const ll lim = 1000000000000000000LL;
    for (int r = 0; r < 150; r++) {
        ll bound = r == 0 ? 0 : lim;
        DynamicSum t(-bound, bound);
        map<ll, ll> a;
        assert(t.query(-bound, bound) == 0 && t.t.size() == 2);
        uniform_int_distribution<ll> coord(-bound, bound);
        for (int q = 0; q < 90; q++) {
            ll x = q % 3 == 0 ? -bound : q % 3 == 1 ? bound : coord(rng);
            ll v = (int(rng() % 91) - 45) * 1000000000000LL;
            t.add(x, v);
            a[x] += v;
            ll l = coord(rng), rr = coord(rng);
            if (l > rr) swap(l, rr);
            ll want = 0, total = 0;
            for (auto [pos, val] : a) {
                if (l <= pos && pos <= rr) want += val;
                total += val;
            }
            size_t nodes = t.t.size();
            assert(t.query(l, rr) == want && t.query(-bound, bound) == total);
            assert(t.query(x, x) == a[x] && t.t.size() == nodes);
        }
    }
}
