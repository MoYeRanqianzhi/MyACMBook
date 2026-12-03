#include "../prelude.h"
#include "../../code/ds/bit.cpp"
#include "../../code/ds/bit-range-sum.cpp"

int main() {
    mt19937_64 rng(20251203);
    RangeAddSum empty(0);
    assert(empty.prefix(0) == 0);
    for (int r = 0; r < 200; r++) {
        int n = r % 41 + 1;
        RangeAddSum t(n);
        vector<ll> a(n + 1);
        for (int q = 0; q < 60; q++) {
            int l = q % 5 == 0 ? 1 : 1 + rng() % n;
            int rr = q % 4 == 0 ? n : l + rng() % (n - l + 1);
            ll v = (int(rng() % 19) - 9) * 1000000000000LL;
            t.add(l, rr, v);
            for (int i = l; i <= rr; i++) a[i] += v;
            int u = 1 + rng() % n, w = u + rng() % (n - u + 1);
            assert(t.query(u, w) == accumulate(a.begin() + u, a.begin() + w + 1, 0LL));
            assert(t.query(1, n) == accumulate(a.begin(), a.end(), 0LL));
            assert(t.prefix(0) == 0);
        }
    }
}
