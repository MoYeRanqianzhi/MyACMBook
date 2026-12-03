#include "../prelude.h"
#include "../../code/ds-adv/odt.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 0; n <= 30; ++n) {
        Runs t(n, -7);
        vector<ll> a(n, -7);
        for (int j = 0; j < 200; ++j) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r)
                swap(l, r);
            if (rng() % 2) {
                ll x = int(rng() % 9) - 4;
                t.assign(l, r, x);
                fill(a.begin() + l, a.begin() + r, x);
            } else
                assert(t.sum(l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
        }
    }
}
