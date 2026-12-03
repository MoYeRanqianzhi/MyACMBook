#include "../prelude.h"
#include "../../code/number-theory/qpow.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    initComb(60);
    vector<vector<ll>> pas(61, vector<ll>(61));
    for (int n = 0; n <= 60; n++) {
        pas[n][0] = 1;
        for (int m = 1; m <= n; m++) pas[n][m] = (pas[n - 1][m - 1] + pas[n - 1][m]) % MOD;
        for (int m = -1; m <= n + 1; m++) assert(C(n, m) == (m < 0 || m > n ? 0 : pas[n][m]));
    }
    for (int r = 0; r < 200; r++) {
        ll a = rnd(0, LLONG_MAX), b = rnd(0, 30), want = 1;
        for (int i = 0; i < b; i++) want = want * (a % MOD) % MOD;
        assert(qpow(a, b) == want);
    }
}
