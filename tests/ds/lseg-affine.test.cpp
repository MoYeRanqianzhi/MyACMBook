#include "../prelude.h"
#include "../../code/ds/lseg-affine.cpp"
#include "../../build/tests/lazy-seg-body.h"

int main() {
    mt19937_64 rng(20251203);
    for (int r = 0; r < 180; r++) {
        int n = r % 33 + 1;
        vector<ll> a(n);
        vector<Info> init(n);
        for (int i = 0; i < n; i++) a[i] = rng() % MOD, init[i] = {a[i], 1};
        LazySeg t(init);
        // 两次整段更新之后只问子区间，迫使树下传复合标记。
        t.rangeApply(0, n, Tag{0, 3});
        t.rangeApply(0, n, Tag{5, 7});
        fill(a.begin(), a.end(), 22);
        assert(t.query(0, 1).sum == 22);
        for (int q = 0; q < 90; q++) {
            int l = q % 5 == 0 ? 0 : rng() % n;
            int rr = q % 3 == 0 ? n : l + rng() % (n - l + 1);
            ll mul = q % 7 == 0 ? 0 : rng() % MOD;
            ll add = q % 11 == 0 ? MOD - 1 : rng() % MOD;
            if (q % 7 == 2) {
                t.modify(l, Info{add, 1});
                a[l] = add;
            } else {
                t.rangeApply(l, rr, Tag{mul, add});
                for (int i = l; i < rr; i++) a[i] = ((__int128)a[i] * mul + add) % MOD;
            }
            int u = rng() % (n + 1), w = u + rng() % (n - u + 1);
            Info got = t.query(u, w);
            assert(got.len == w-u && got.sum == accumulate(a.begin() + u, a.begin() + w, 0LL) % MOD);
        }
    }
}
