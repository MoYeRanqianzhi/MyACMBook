#include "../prelude.h"
#include "../../code/comb-linalg/inclusion.cpp"

int main() {
    mt19937 rng(337);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 120;
        vector<ll> a(rng() % 9);
        int want = 0;
        for (ll& x : a)
            x = 1 + rng() % 20;
        for (int i = 1; i <= n; i++)
            want += any_of(all(a), [&](ll x) { return i % x == 0; });
        assert(divisible(n, a) == want);
    }
    assert(divisible(100, {LLONG_MAX, 10, 10}) == 10);
}
