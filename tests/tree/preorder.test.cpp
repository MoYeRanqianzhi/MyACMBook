#include "../prelude.h"
#include "../../code/tree/preorder.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 1; n < 60; ++n) {
        vector<vector<int>> g(n);
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            g[p].push_back(i);
            g[i].push_back(p);
        }
        int r = rng() % n;
        TreeOrder t(g, r);
        vector<int> d(n, -1), q{r};
        d[r] = 0;
        for (int i = 0; i < sz(q); ++i)
            for (int v : g[q[i]])
                if (d[v] < 0)
                    d[v] = 1 + d[q[i]], q.push_back(v);
        assert(d == t.dep);
        for (int i = 0; i < n; ++i) {
            vector<int> s(n);
            for (int u = i; u != -1; u = t.par[u])
                s[u] = 1;
            for (int j = 0; j < n; ++j)
                assert(t.above(j, i) == bool(s[j]));
            assert(t.order[t.tin[i]] == i);
        }
    }
}
