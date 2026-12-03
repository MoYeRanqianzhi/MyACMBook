#include "../prelude.h"
#include "../../code/graph/dij.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    for (int r = 0; r < 200; r++) {
        int n = rnd(1, 8);
        vector<vector<pair<int, ll>>> g(n);
        vector<vector<ll>> f(n, vector<ll>(n, LLONG_MAX / 4));
        for (int i = 0; i < n; i++) f[i][i] = 0;
        for (int e = rnd(0, 20); e--;) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            ll w = rnd(0, 20);
            g[u].push_back({v, w}), f[u][v] = min(f[u][v], w);
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) f[i][j] = min(f[i][j], f[i][k] + f[k][j]);
        int s = rnd(0, n - 1);
        auto d = dijkstra(g, s);
        for (int v = 0; v < n; v++) assert(d[v] == (f[s][v] >= LLONG_MAX / 4 ? LLONG_MAX : f[s][v]));
    }
}
