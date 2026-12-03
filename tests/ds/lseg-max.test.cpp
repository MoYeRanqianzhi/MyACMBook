#include "../prelude.h"
#include "../../code/ds/lseg-max.cpp"
#include "../../build/tests/lazy-seg-body.h"

int main() {
    mt19937_64 rng(20251203);
    LazySeg edge(vector<Info>{{LLONG_MIN, 1}, {LLONG_MIN + 1, 1}});
    assert(edge.query(0, 1).mx == LLONG_MIN && edge.query(1, 1).len == 0);
    for (int r = 0; r < 180; r++) {
        int n = r % 33 + 1;
        LazySeg t(n);
        vector<ll> a(n);
        for (int q = 0; q < 90; q++) {
            int l = q % 5 == 0 ? 0 : rng() % n;
            int rr = q % 3 == 0 ? n : l + rng() % (n - l + 1);
            ll v = (int(rng() % 11) - 5) * 1000000000000LL;
            if (q % 7 == 0) {
                t.modify(l, Info{v, 1});
                a[l] = v;
            } else {
                t.rangeApply(l, rr, Tag{v});
                for (int i = l; i < rr; i++) a[i] += v;
            }
            int u = rng() % n, w = u + 1 + rng() % (n - u);
            Info got = t.query(u, w);
            assert(got.len == w-u && got.mx == *max_element(a.begin() + u, a.begin() + w));
            assert(t.query(w, w).len == 0);
        }
    }
}
