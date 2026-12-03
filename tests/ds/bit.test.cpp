#include "../prelude.h"
#include "../../code/ds/bit.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    BIT<ll> empty;
    assert(empty.sum(0) == 0 && empty.query(1, 0) == 0 && empty.kth(1) == 1);
    for (int r = 0; r < 200; r++) {
        int n = rnd(1, 40);
        BIT<ll> b(n);
        vector<ll> a(n + 1);
        for (int q = 0; q < 60; q++) {
            int i = rnd(1, n);
            ll v = q == 0 ? 1000000000000LL : rnd(-a[i], 5);
            b.add(i, v), a[i] += v;
            int l = rnd(1, n), rr = rnd(l, n);
            assert(b.query(l, rr) == accumulate(a.begin() + l, a.begin() + rr + 1, 0LL));
            ll k = rnd(1, b.sum(n) + 1);
            int p = 1;
            ll pre = a[1];
            while (p <= n && pre < k) p++, pre += (p <= n ? a[p] : 0);
            assert(b.kth(k) == p);
        }
    }
}
