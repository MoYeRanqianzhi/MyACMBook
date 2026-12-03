#include "../prelude.h"
#include "../../code/ds/dsu.cpp"
#include "../../code/ds-adv/first-link.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 150; ++z) {
        int n = 1 + rng() % 12, m = rng() % 30;
        vector<pii> e, q;
        for (int i = 0; i < m; ++i)
            e.emplace_back(1 + rng() % n, 1 + rng() % n);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                q.emplace_back(i, j);
        vector<int> a(n * n, m + 1), c(n + 1);
        iota(all(c), 0);
        for (int k = 0; k <= m; ++k) {
            if (k) {
                auto [u, v] = e[k - 1];
                int old = c[v], to = c[u];
                replace(all(c), old, to);
            }
            for (int i = 0; i < n * n; ++i)
                if (c[q[i].first] == c[q[i].second])
                    a[i] = min(a[i], k);
        }
        assert(firstLink(n, e, q) == a);
    }
}
