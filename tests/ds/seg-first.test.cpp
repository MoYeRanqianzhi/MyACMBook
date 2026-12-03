#include "../prelude.h"
#include "../../code/ds/seg-first.cpp"

int main() {
    mt19937_64 rng(20251203);
    constexpr ll edge[]{LLONG_MIN, LLONG_MAX, 0, -1, 1};
    for (int r = 0; r < 200; r++) {
        int n = r % 41 + 1;
        FirstGE t(n);
        vector<ll> a(n + 1);
        for (int q = 0; q < 90; q++) {
            int i = 1 + rng() % n;
            ll v = q % 2 ? edge[rng() % size(edge)] : int(rng() % 31) - 15;
            t.set(i, v);
            a[i] = v;
            int l = 1 + rng() % n, rr = l + rng() % (n - l + 1);
            ll x = q % 2 ? edge[rng() % size(edge)] : int(rng() % 31) - 15;
            int want = -1;
            for (int j = l; j <= rr; j++) if (a[j] >= x) { want = j; break; }
            assert(t.first(l, rr, x) == want);
            assert(t.first(l, rr, LLONG_MIN) == l);
        }
    }
}
