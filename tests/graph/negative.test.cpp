#include "../prelude.h"
#include "../../code/graph/negative.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 300; ++z) {
        int n = 1 + rng() % 8, s = rng() % n;
        vector<Arc> e;
        vector<vector<pair<int, ll>>> g(n);
        vector<vector<ll>> d(n, vector<ll>(n, LINF));
        for (int i = 0; i < n; ++i)
            d[i][i] = 0;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (rng() % 4 == 0) {
                    ll w = int(rng() % 11) - 5;
                    d[i][j] = min(d[i][j], w);
                    e.emplace_back(i, j, w);
                    g[i].emplace_back(j, w);
                }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (d[i][k] != LINF && d[k][j] != LINF)
                        d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        bool neg = false;
        for (int i = 0; i < n; ++i)
            neg |= d[s][i] != LINF && d[i][i] < 0;
        auto a = bellman(n, e, s), b = spfa(g, s);
        assert(a == b && bool(a) == !neg);
        if (a) {
            replace(all(d[s]), LINF, LLONG_MAX);
            assert(*a == d[s]);
        }
    }
}
