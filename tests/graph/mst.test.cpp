#include "../prelude.h"
#include "../../code/ds/dsu.cpp"
#include "../../code/graph/mst.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 250; ++z) {
        int n = 1 + rng() % 6, m = rng() % 11;
        vector<tuple<ll, int, int>> e;
        vector<vector<pair<int, ll>>> g(n);
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n, w = int(rng() % 21) - 10;
            e.emplace_back(w, u + 1, v + 1);
            g[u].emplace_back(v, w);
            g[v].emplace_back(u, w);
        }
        optional<ll> best;
        for (int s = 0; s < (1 << m); ++s)
            if (popcount(unsigned(s)) == n - 1) {
                vector<int> c(n + 1);
                iota(all(c), 0);
                ll sum = 0;
                for (int i = 0; i < m; ++i)
                    if (s >> i & 1) {
                        auto [w, u, v] = e[i];
                        int old = c[u], to = c[v];
                        replace(all(c), old, to);
                        sum += w;
                    }
                if (count(all(c), c[1]) == n && (!best || sum < *best))
                    best = sum;
            }
        assert(kruskal(n, e) == best && prim(g) == best);
    }
}
