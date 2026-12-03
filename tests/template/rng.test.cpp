#include "../prelude.h"
#include "../../code/template/rng.cpp"

int main() {
    constexpr unsigned seed = 20251030;
    rng.seed(seed);
    mt19937_64 ref(seed);
    mt19937 input(seed + 1);
    for (int r = 0; r < 1000; r++) {
        ll a = (ll)input() - (1LL << 31), b = a + input() % 1000;
        assert(rnd(a, b) == uniform_int_distribution<ll>(a, b)(ref));
    }
    for (ll x : {LLONG_MIN, -1LL, 0LL, LLONG_MAX}) assert(rnd(x, x) == x);
    for (int i = 0; i < 10; i++) {
        ll x = rnd(LLONG_MIN, LLONG_MAX);
        assert(x != LLONG_MIN && x != LLONG_MAX);
    }
}
