#include "../prelude.h"
#include "../../code/number-theory/sieve.cpp"
#include "../../code/number-theory/prime-tables.cpp"

int main() {
    mt19937 rng(121);
    for (int t = 0; t < 100; t++) {
        int n = t ? rng() % 1000 : 0;
        sieve(n);
        auto a = eratosthenes(n);
        auto u = mobius(minp);
        for (int x = 1; x <= n; x++) {
            int divs = 0, sum = 0;
            for (int d = 1; d <= x; d++)
                if (x % d == 0)
                    ++divs, sum += u[d];
            assert(a[x] == (divs == 2) && sum == (x == 1));
        }
    }
}
