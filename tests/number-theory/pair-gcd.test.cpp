#include "../prelude.h"
#include "../../code/number-theory/pair-gcd.cpp"

int main() {
    mt19937 rng(20261204);
    assert(pairGcd({}, 0) == vector<ll>{0});
    assert((pairGcd({2, 4, 4}, 4) == vector<ll>{0, 0, 2, 0, 1}));
    // 十万个 6 两两成对，约 5e9 对，扣减量也超过 int；整张表都要对，不只看 f[6]。
    assert((pairGcd(vector<int>(100000, 6), 6) == vector<ll>{0, 0, 0, 0, 0, 0, 4999950000LL}));
    for (int rep = 0; rep < 500; ++rep) {
        int m = 1 + rng() % 40;
        vector<int> a(rng() % 30);
        for (int& x : a) x = 1 + rng() % m;
        vector<ll> expected(m + 1);
        for (int i = 0; i < sz(a); ++i) for (int j = 0; j < i; ++j)
            ++expected[gcd(a[i], a[j])];
        assert(pairGcd(a, m) == expected);
    }
}
