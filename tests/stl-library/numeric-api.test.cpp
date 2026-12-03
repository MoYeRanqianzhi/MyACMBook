#include "../prelude.h"
#include "../../code/stl-library/numeric-api.cpp"

int main() {
    mt19937 g(103);
    for (int n = 0; n < 45; ++n) {
        vector<int> a(n); for (int& x : a) x = int(g() % 17) - 8;
        if (n >= 2) a[0] = a[1] = INT_MAX;
        auto p = prefixSums(a); ll sum = 0, prod = 0; assert(p[0] == 0);
        vector<ll> b(n), diff(n); iota(all(b), -2LL);
        for (int i = 0; i < n; ++i) {
            sum += a[i]; prod += ll(a[i]) * (i - 2);
            assert(p[i+1] == sum && b[i] == i-2);
        }
        assert(accumulate(all(a), 0LL) == sum);
        assert(inner_product(all(a), b.begin(), 0LL) == prod);
        adjacent_difference(p.begin()+1, p.end(), diff.begin());
        assert(equal(all(diff), all(a)));
    }
    for (int a = -15; a <= 15; ++a) for (int b = -15; b <= 15; ++b) {
        int d = 0, m = 0;
        for (int k = 1; k <= 15; ++k) if (a % k == 0 && b % k == 0) d = k;
        if (!a && !b) d = 0;
        if (a && b) { m = 1; while (m % a || m % b) ++m; }
        assert(gcd(a,b) == d && lcm(a,b) == m && midpoint(a,b) == a+(b-a)/2);
    }
    assert(midpoint(LLONG_MIN, LLONG_MAX) == -1 && midpoint(LLONG_MAX, LLONG_MIN) == 0);
}
