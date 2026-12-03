#include "../prelude.h"
#include "../../code/number-theory/sieve.cpp"
#include "../../code/number-theory/prime-tables.cpp"
#include "../../code/number-theory/du-sieve.cpp"

int main() {
    sieve(1200);
    auto mu = mobius(minp);
    auto ph = phi;
    partial_sum(all(mu), mu.begin());
    partial_sum(all(ph), ph.begin());
    mt19937 rng(771);
    for (int b : {1, 17, 100}) {
        DuSieve d(b);
        for (int i = 0; i < 500; i++) {
            int n = i ? rng() % 1201 : 0;
            assert(d.sum(n) == make_pair((ll)ph[n], (ll)mu[n]));
        }
    }
}
