#include "../prelude.h"
#include "../../code/ds-adv/blocks.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 0; n < 41; ++n) {
        vector<ll> a(n, 10000000000LL);
        Blocks t(a);
        for (int j = 0; j < 100; ++j) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r)
                swap(l, r);
            ll d = int(rng() % 51) - 25;
            t.add(l, r, d);
            for (int i = l; i < r; ++i)
                a[i] += d;
            for (int i = 0; i < n; ++i)
                assert(t.get(i) == a[i]);
        }
    }
}
