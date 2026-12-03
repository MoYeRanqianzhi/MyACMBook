#include "../prelude.h"
#include "../../code/graph-adv/matching.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 400; ++z) {
        int n = rng() % 8, m = rng() % 8;
        vector<vector<int>> g(n);
        for (auto &vs : g)
            for (int v = 0; v < m; ++v)
                if (rng() % 2)
                    vs.push_back(v);
        auto dfs = [&](auto &&self, int i, int mask) -> int {
            if (i == n)
                return 0;
            int a = self(self, i + 1, mask);
            for (int v : g[i])
                if (!(mask >> v & 1))
                    a = max(a, 1 + self(self, i + 1, mask | 1 << v));
            return a;
        };
        auto l = hopcroft(g, m);
        set<int> s;
        for (int u = 0; u < n; ++u)
            if (l[u] >= 0) {
                assert(count(all(g[u]), l[u]));
                assert(s.insert(l[u]).second);
            }
        assert(sz(s) == dfs(dfs, 0, 0));
    }
}
