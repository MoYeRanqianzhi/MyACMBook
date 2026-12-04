#include "../prelude.h"
#include "../../code/graph-adv/kuhn.cpp"
#include "../../code/graph-adv/bipartite-cover.cpp"

int main() {
    mt19937 rng(20261204);
    for (int rep = 0; rep < 500; ++rep) {
        int n = rng() % 6, m = rng() % 6;
        vector<vector<int>> g(n);
        for (auto& row : g) for (int v = 0; v < m; ++v) {
            int copies = rng() % 3;
            while (copies--) row.push_back(v);
        }
        Kuhn k(g, m); int matched = k.run();
        auto [l, r] = minCover(k);
        int got = count(all(l), true) + count(all(r), true);
        for (int u = 0; u < n; ++u) for (int v : g[u]) assert(l[u] || r[v]);
        int best = n + m;
        for (int mask = 0; mask < (1 << (n + m)); ++mask) {
            bool ok = true;
            for (int u = 0; u < n; ++u) for (int v : g[u])
                if (!(mask >> u & 1) && !(mask >> (n + v) & 1)) ok = false;
            if (ok) best = min(best, popcount(unsigned(mask)));
        }
        assert(got == best && matched == best);
    }
}
