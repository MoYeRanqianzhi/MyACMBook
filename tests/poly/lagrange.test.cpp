#include "../prelude.h"
#include "../../code/number-theory/qpow.cpp"
#include "../../code/poly/lagrange.cpp"

int main() {
    mt19937_64 rng(121);
    for (int t = 0; t < 500; t++) {
        vector<ll> c(1 + rng() % 40), y;
        for (ll& z : c)
            z = rng() % MOD;
        auto eval = [&](ll x) {
            x = (x % MOD + MOD) % MOD;
            ll v = 0;
            for (auto i = c.rbegin(); i != c.rend(); ++i)
                v = (v * x + *i) % MOD;
            return v;
        };
        for (int i = 0; i < sz(c); i++)
            y.push_back(eval(i));
        for (ll x : {0LL, (ll)sz(c) - 1, LLONG_MIN, LLONG_MAX, (ll)rng()})
            assert(interpolate(y, x) == eval(x));
    }
}
