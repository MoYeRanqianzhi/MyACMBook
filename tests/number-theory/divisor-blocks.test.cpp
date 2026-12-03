#include "../prelude.h"
#include "../../code/number-theory/sieve.cpp"
#include "../../code/number-theory/prime-tables.cpp"
#include "../../code/number-theory/divisor-blocks.cpp"

int main() {
    sieve(180);
    auto u = mobius(minp);
    vector<ll> pref(181);
    partial_sum(all(u), pref.begin());
    mt19937 rng(121);
    for (int t = 0; t < 200; t++) {
        int n = rng() % 181, m = rng() % 181, s = 0, c = 0;
        for (int x = 1; x <= n; x++) {
            s += n / x;
            for (int y = 1; y <= m; y++)
                c += gcd(x, y) == 1;
        }
        assert(s == floorSum(n) && c == coprimePairs(n, m, pref));
    }
    // 两种反演分别恢复约数和、倍数和的原数组。
    vector<int> f(181), d(181), b(181);
    for (int i = 1; i <= 180; i++)
        f[i] = (int)(rng() % 39) - 19;
    for (int i = 1; i <= 180; i++)
        for (int j = i; j <= 180; j += i)
            d[j] += f[i], b[i] += f[j];
    for (int i = 1; i <= 180; i++) {
        int x = 0, y = 0;
        for (int k = 1; k <= i; k++)
            if (i % k == 0)
                x += u[k] * d[i / k];
        for (int j = i; j <= 180; j += i)
            y += u[j / i] * b[j];
        assert(x == f[i] && y == f[i]);
    }
}
