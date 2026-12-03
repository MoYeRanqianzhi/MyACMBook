#include "../prelude.h"
#include "../../code/number-theory/trial-factor.cpp"

int main() {
    mt19937 rng(731);
    for (int t = 0; t < 200; t++) {
        int n = t ? 1 + rng() % 5000 : 1;
        ll cnt = 0, sum = 0;
        for (int i = 1; i <= n; i++)
            if (n % i == 0)
                ++cnt, sum += i;
        assert(divisorStats(n) == make_pair(cnt, sum));
        ll prod = 1, last = 1;
        for (auto [p, e] : trialFactor(n)) {
            assert(p > last && e > 0);
            last = p;
            for (int j = 2; j < p; j++)
                assert(p % j);
            while (e--)
                prod *= p;
        }
        assert(prod == n);
    }
}
