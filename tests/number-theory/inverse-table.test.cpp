#include "../prelude.h"
#include "../../code/number-theory/inverse-table.cpp"

int main() {
    mt19937 rng(731);
    for (int p : {2, 3, 17, 1009, 2147483647})
        for (int t = 0; t < 50; t++) {
            int n = rng() % min(p, 500);
            auto v = inverseTable(n, p);
            assert(sz(v) == n + 1 && !v[0]);
            for (int i = 1; i <= n; i++)
                assert((ll)i * v[i] % p == 1);
        }
}
