#include "../prelude.h"
#include "../../code/number-theory/mint.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    const ll P = 998244353;
    for (int r = 0; r < 200 * 10; r++) {
        ll a = rnd(-(ll)4e18, (ll)4e18), b = rnd(-(ll)4e18, (ll)4e18);
        if (r == 0) a = LLONG_MIN, b = LLONG_MAX;
        ll ra = (a % P + P) % P, rb = (b % P + P) % P;
        Mint x = a, y = b;
        assert(x.v == ra && y.v == rb);
        assert((x + y).v == (ra + rb) % P && (x - y).v == (ra - rb + P) % P && (x * y).v == ra * rb % P);
        assert((-x).v == (P - ra) % P);
        if (rb) assert((x / y * y) == x && (y * y.inv()).v == 1);
        ll k = rnd(0, 20), want = 1;
        for (int i = 0; i < k; i++) want = want * ra % P;
        assert(x.pow(k).v == want);
    }
}
