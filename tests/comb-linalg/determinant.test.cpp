#include "../prelude.h"
#include "../../code/number-theory/mint.cpp"
#include "../../code/comb-linalg/determinant.cpp"

int main() {
    mt19937 rng(71);
    for (int t = 0; t < 240; t++) {
        int n = rng() % 6;
        vector a(n, vector<Mint>(n));
        vector<int> p(n);
        iota(all(p), 0);
        for (auto& row : a)
            for (auto& x : row)
                x = (int)(rng() % 9) - 4;
        Mint d = 0;
        do {
            Mint v = 1;
            for (int i = 0; i < n; i++) {
                v *= a[i][p[i]];
                for (int j = 0; j < i; j++)
                    if (p[j] > p[i])
                        v = -v;
            }
            d += v;
        } while (next_permutation(all(p)));
        assert(det(a) == d);
        ++n;
        vector<pii> e(rng() % 10);
        for (auto& [u, v] : e)
            u = rng() % n, v = rng() % n;
        int cnt = 0;
        for (int mask = 0; mask < (1 << sz(e)); mask++)
            if (popcount((unsigned)mask) == n - 1) {
                vector<int> comp(n);
                iota(all(comp), 0);
                for (int j = 0; j < sz(e); j++)
                    if (mask >> j & 1) {
                        auto [u, v] = e[j];
                        int from = comp[u], to = comp[v];
                        for (int& x : comp)
                            if (x == from)
                                x = to;
                    }
                cnt += *min_element(all(comp)) == *max_element(all(comp));
            }
        assert(treeCount(n, e) == cnt);
    }
}
