#include "../prelude.h"
#include "../../code/ds/lseg-assign.cpp"
#include "../../build/tests/lazy-seg-body.h"

int main() {
    mt19937_64 rng(20251203);
    LazySeg empty;
    assert(empty.query(0, 0).len == 0);
    for (int r = 0; r < 180; r++) {
        int n = r % 33 + 1;
        LazySeg t(n);
        vector<ll> a(n);
        for (int q = 0; q < 90; q++) {
            int l = q % 5 == 0 ? 0 : rng() % n;
            int rr = q % 3 == 0 ? n : l + rng() % (n - l + 1);
            ll v = q % 7 == 0 ? 0 : (int(rng() % 11) - 5) * 1000000000000LL;
            if (q % 7 == 2) {
                t.modify(l, Info{v, 1});
                a[l] = v;
            } else {
                bool active = q % 13 != 0;
                t.rangeApply(l, rr, Tag{v, active});
                if (active) fill(a.begin() + l, a.begin() + rr, v);
            }
            int u = rng() % (n + 1), w = u + rng() % (n - u + 1);
            Info got = t.query(u, w);
            assert(got.len == w-u && got.sum == accumulate(a.begin() + u, a.begin() + w, 0LL));
        }
    }
}
