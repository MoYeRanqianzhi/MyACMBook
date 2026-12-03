#include "../prelude.h"
#include "../../code/ds-adv/persistent-kth.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 0; n < 40; ++n) {
        vector<int> a(n);
        for (int &x : a)
            x = int(rng() % 7) - 3;
        if (n > 1)
            a.front() = INT_MIN, a.back() = INT_MAX;
        PrefixKth t(a);
        for (int l = 0; l <= n; ++l)
            for (int r = l; r <= n; ++r) {
                vector<int> b(a.begin() + l, a.begin() + r);
                sort(all(b));
                assert(!t.kth(l, r, 0) && !t.kth(l, r, r - l + 1));
                for (int k = 1; k <= r - l; ++k)
                    assert(t.kth(l, r, k) == b[k - 1]);
            }
    }
}
