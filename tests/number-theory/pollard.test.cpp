#include "../prelude.h"
#include "../../code/number-theory/pollard.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    assert(rhoStep(2, ULLONG_MAX - 1, ULLONG_MAX) == 3);
    for (int i = 0; i < 500; i++) {
        u64 n = rng() | 1ULL, x = rng() % n, c = rng() % n;
        assert(rhoStep(x, c, n) == ((__uint128_t)x * x + c) % n);
    }
    assert(factorize(4294967291ULL * 4294967291ULL) ==
           vector<u64>({4294967291ULL, 4294967291ULL}));
    auto slow = [](u64 n) {
        if (n < 2) return false;
        for (u64 d = 2; d * d <= n; d++)
            if (n % d == 0) return false;
        return true;
    };
    for (u64 n = 0; n <= 20000; n++) assert(isPrime(n) == slow(n));
    for (u64 n : {561ULL, 41041ULL, 825265ULL, 3215031751ULL, 2152302898747ULL, 3474749660383ULL}) assert(!isPrime(n));
    for (u64 p : {998244353ULL, 1000000007ULL, 2147483647ULL, 2305843009213693951ULL}) assert(isPrime(p));
    assert(factorize(1000000016000000063ULL) == vector<u64>({1000000007ULL, 1000000009ULL}));
    assert(factorize(1) == vector<u64>());
    assert(factorize(ULLONG_MAX) == vector<u64>({3, 5, 17, 257, 641, 65537, 6700417}));
    for (int r = 0; r < 200; r++) {
        u64 n = rnd(1, (ll)1e15);
        auto f = factorize(n);
        u64 prod = 1;
        for (u64 p : f) {
            assert(isPrime(p));
            prod *= p;
        }
        assert(prod == n && is_sorted(f.begin(), f.end()));
    }
}
