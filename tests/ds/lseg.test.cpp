#include "../prelude.h"
#include "../../code/ds/lseg.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    LazySeg empty;
    empty.rangeApply(0, 0, Tag{42});
    assert(empty.query(0, 0).sum == 0 && empty.query(0, 0).len == 0);
    for (int r = 0; r < 200; r++) {
        int n = rnd(1, 30);
        vector<ll> a(n);
        vector<Info> init(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-50, 50), init[i] = {a[i], 1};
        LazySeg t(init);
        for (int q = 0; q < 50; q++) {
            int l = rnd(0, n - 1), rr = rnd(l, n), op = rnd(0, 2);
            if (op == 0) {
                ll v = rnd(-1000000000000LL, 1000000000000LL);
                t.rangeApply(l, rr, Tag{v});
                for (int i = l; i < rr; i++) a[i] += v;
            } else if (op == 1) {
                ll v = rnd(-1000000000000LL, 1000000000000LL);
                t.modify(l, Info{v, 1}), a[l] = v;
            } else {
                Info got = t.query(l, rr);
                assert(got.sum == accumulate(a.begin() + l, a.begin() + rr, 0LL) && got.len == rr - l);
            }
        }
    }
}
