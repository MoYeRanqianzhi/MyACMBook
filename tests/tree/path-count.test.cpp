#include "../prelude.h"
#include "../../code/tree/hld.cpp"
#include "../../code/tree/path-count.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 1; n < 50; ++n) {
        vector<vector<int>> g(n);
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            g[i].push_back(p);
            g[p].push_back(i);
        }
        HLD h(g, rng() % n);
        vector<pii> paths;
        vector<ll> a(n), b(n);
        for (int j = 0; j < 2 * n; ++j) {
            int u = rng() % n, v = rng() % n;
            paths.emplace_back(u, v);
            vector<int> p(n, -1), q{u};
            p[u] = u;
            for (int k = 0; k < n; ++k)
                for (int y : g[q[k]])
                    if (p[y] < 0)
                        p[y] = q[k], q.push_back(y);
            for (int x = v; x != u; x = p[x]) {
                ++a[x];
                ++b[h.par[x] == p[x] ? x : p[x]];
            }
            ++a[u];
        }
        assert(a == pathCount(h, paths, false));
        assert(b == pathCount(h, paths, true));
    }
}
