#include "../prelude.h"
#include "../../code/basic/subset-count.cpp"

int main() {
    mt19937 rng(20261204);
    assert(subsetCount({}, 0) == 1 && subsetCount({}, 1) == 0);
    assert(subsetCount({2, -2, 2}, 0) == 3);
    assert(subsetCount({3000000000LL, 3000000000LL}, 6000000000LL) == 1);
    assert(subsetCount(vector<ll>(32), 0) == (1LL << 32));
    for (int rep = 0; rep < 350; ++rep) {
        vector<ll> a(rng() % 13);
        for (ll& x : a) x = int(rng() % 11) - 5;
        ll t = int(rng() % 17) - 8, expected = 0;
        for (int mask = 0; mask < (1 << sz(a)); ++mask) {
            ll sum = 0;
            for (int i = 0; i < sz(a); ++i) if (mask >> i & 1) sum += a[i];
            expected += sum == t;
        }
        assert(subsetCount(a, t) == expected);
    }
}
