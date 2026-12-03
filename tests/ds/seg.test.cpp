#include "../prelude.h"
#include "../../code/ds/seg.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    for (int r = 0; r < 200; r++) {
        int n = rnd(1, 30);
        SegTree t(n);
        vector<ll> a(n + 1);
        for (int q = 0; q < 50; q++) {
            int l = rnd(1, n), rr = rnd(l, n);
            if (rnd(0, 1)) {
                ll v = rnd(-1000000000000LL, 1000000000000LL);
                t.add(l, rr, v);
                for (int i = l; i <= rr; i++) a[i] += v;
            } else {
                assert(t.query(l, rr) == accumulate(a.begin() + l, a.begin() + rr + 1, 0LL));
            }
        }
        t.init(n);
        assert(t.query(1, n) == 0);
    }
}
