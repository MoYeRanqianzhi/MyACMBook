#include "../prelude.h"
#include "../../code/number-theory/mint.cpp"
#include "../../code/number-theory/min25.cpp"
#include "../../code/number-theory/sieve.cpp"
#include "../../code/number-theory/prime-tables.cpp"
#include "../../code/number-theory/du-sieve.cpp"

using Z = Min25::Z;
auto phiPower = [](ll p, int, ll q) { return Z(q - q / p); };
auto muPower = [](ll, int e, ll) { return Z(e == 1 ? -1 : 0); };
auto productPower = [](ll, int, ll q) { return Z(q) * Z(q - 1); };

int main() {
    int limit = 1000000;
    sieve(limit);
    auto mu = mobius(minp);
    vector<int> pi(limit + 1);
    vector<Z> ph(limit + 1), mob(limit + 1), prod(limit + 1), f(limit + 1);
    f[1] = 1;
    for (int x = 1; x <= limit; ++x) {
        if (x > 1) {
            int p = minp[x], rest = x;
            do { rest /= p; } while (rest % p == 0);
            ll q = x / rest;
            f[x] = f[rest] * Z(q * (q - 1));
        }
        pi[x] = pi[x - 1] + (minp[x] == x);
        ph[x] = ph[x - 1] + phi[x]; mob[x] = mob[x - 1] + mu[x];
        prod[x] = prod[x - 1] + f[x];
    }
    auto check = [&](int n) {
        Min25 s(n);
        auto c = s.counts(); auto g = s.primeSums();
        auto sq = s.primeTable([](ll p) { return Z(p * p); }, [](ll v) {
            return Z(v) * Z(v + 1) * Z(2 * v + 1) * Z(166666668) - 1;
        });
        vector<Z> mg(sz(c));
        for (int i = 0; i < sz(c); ++i) {
            assert(s.id(s.val[i]) == i && c[i] == pi[s.val[i]]);
            sq[i] -= g[i]; g[i] -= c[i]; mg[i] = -c[i];
        }
        assert(s.sum(g, phiPower) == ph[n]);
        assert(s.sum(mg, muPower) == mob[n]);
        assert(s.sum(sq, productPower) == prod[n]);
    };
    for (int n = 1; n <= 3000; ++n) check(n);
    mt19937 rng(25001);
    for (int i = 0; i < 48; ++i) check(1 + rng() % limit);
    check(limit);

    int n = 2000000000;
    Min25 s(n);
    auto c = s.counts(); auto g = s.primeSums();
    vector<Z> mg(sz(c));
    for (int i = 0; i < sz(c); ++i) { g[i] -= c[i]; mg[i] = -c[i]; }
    auto [a, b] = DuSieve(limit).sum(n);
    assert(s.sum(g, phiPower) == Z(a) && s.sum(mg, muPower) == Z(b));

    // n 超过 int 的范围，递归里的商必须用 ll。欧拉函数之和的精确值 30396355092886216366 超出 64 位，
    // 由独立的大整数程序求出，模 MOD 为 111732206；梅滕斯函数 M(10^10) = -33722 是公开的数值。
    Min25 big(10000000000LL);
    c = big.counts(); g = big.primeSums(); mg.assign(sz(c), 0);
    for (int i = 0; i < sz(c); ++i) { g[i] -= c[i]; mg[i] = -c[i]; }
    assert(big.sum(g, phiPower) == Z(111732206));
    assert(big.sum(mg, muPower) == Z(-33722));
}
