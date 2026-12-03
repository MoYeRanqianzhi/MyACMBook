#include "../prelude.h"
#include "../../code/number-theory/exgcd.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    assert(invMod(LLONG_MAX - 1, LLONG_MAX) == LLONG_MAX - 1);
    auto single = crt({LLONG_MAX - 1}, {LLONG_MAX});
    assert(single.first == LLONG_MAX - 1 && single.second == LLONG_MAX);
    assert(crt({1, LLONG_MIN}, {3, 5}).first == 7);
    for (int r = 0; r < 200 * 5; r++) {
        ll a = rnd(0, 1e12), b = rnd(0, 1e12), x, y;
        if (r == 0) a = LLONG_MAX, b = 0;
        if (r == 1) a = 0, b = LLONG_MAX;
        if (!a && !b) continue;
        ll g = exgcd(a, b, x, y);
        assert(g == gcd(a, b) && (__int128)a * x + (__int128)b * y == g);
    }
    for (ll m = 1; m <= 60; m++)
        for (ll a = -5; a <= 70; a++) {
            ll want = -1;
            for (ll x = 0; x < m && want == -1; x++)
                if ((((__int128)a * x) % m + m) % m == 1 % m) want = x;
            assert(invMod(a, m) == want);
        }
    for (int r = 0; r < 200 * 5; r++) {
        int k = rnd(0, 3);
        vector<ll> rs(k), ms(k);
        for (int i = 0; i < k; i++) ms[i] = rnd(1, 12), rs[i] = rnd(0, ms[i] - 1);
        ll L = 1;
        for (ll m : ms) L = lcm(L, m);
        ll want = -1;
        for (ll x = 0; x < L && want == -1; x++) {
            bool ok = true;
            for (int i = 0; i < k; i++) ok &= x % ms[i] == rs[i];
            if (ok) want = x;
        }
        auto [R, M] = crt(rs, ms);
        assert(R == want && (want == -1 || M == L));
    }
}
