#include "../prelude.h"
#include "../../code/basic/target-subarrays.cpp"

int main() {
    mt19937 rng(20261204);
    assert(targetSubarrays({}, 0) == 0);
    assert(targetSubarrays({1, -1, 1}, 0) == 2);
    assert(targetSubarrays({2000000000, 2000000000}, 4000000000LL) == 1);
    // 前缀和 0 与 2^32 若按 int 当键会被当成同一个值，误数出一个区间。
    assert(targetSubarrays({1LL << 32}, 0) == 0);
    assert(targetSubarrays(vector<ll>(100000), 0) == 5000050000LL);
    for (int rep = 0; rep < 600; ++rep) {
        vector<ll> a(rng() % 19);
        for (ll& x : a) x = int(rng() % 9) - 4;
        ll k = int(rng() % 15) - 7, expected = 0;
        for (int l = 0; l < sz(a); ++l) {
            ll s = 0;
            for (int r = l; r < sz(a); ++r) expected += (s += a[r]) == k;
        }
        assert(targetSubarrays(a, k) == expected);
    }
}
