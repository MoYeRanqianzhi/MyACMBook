#include "../prelude.h"
#include "../../code/ds/minimum-sum.cpp"

int main() {
    mt19937 rng(20261204);
    assert(minimumSum({}) == 0 && minimumSum({2, 2}) == 6);
    vector<ll> large(100001, 2); large[50000] = 1;
    assert(minimumSum(large) == 2 * (100001LL * 100002 / 2) - 50001LL * 50001);
    for (int rep = 0; rep < 600; ++rep) {
        vector<ll> a(rng() % 22);
        for (ll& x : a) x = int(rng() % 9) - 4;
        ll expected = 0;
        for (int l = 0; l < sz(a); ++l) {
            ll m = a[l];
            for (int r = l; r < sz(a); ++r) expected += m = min(m, a[r]);
        }
        assert(minimumSum(a) == expected);
    }
}
