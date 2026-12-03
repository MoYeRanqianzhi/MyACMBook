#include "../prelude.h"
#include "../../code/ds/bit.cpp"
#include "../../code/ds/bit-range-point.cpp"

int main() {
    mt19937_64 rng(20251203);
    RangeAddPoint empty(0);
    assert(empty.d.sum(0) == 0);
    for (int r = 0; r < 200; r++) {
        int n = r % 41 + 1;
        RangeAddPoint t(n);
        vector<ll> a(n + 1);
        for (int q = 0; q < 60; q++) {
            int l = q % 5 == 0 ? 1 : 1 + rng() % n;
            int rr = q % 4 == 0 ? n : l + rng() % (n - l + 1);
            ll v = (int(rng() % 19) - 9) * 1000000000000LL;
            t.add(l, rr, v);
            for (int i = l; i <= rr; i++) a[i] += v;
            for (int i = 1; i <= n; i++) assert(t.get(i) == a[i]);
        }
    }
}
