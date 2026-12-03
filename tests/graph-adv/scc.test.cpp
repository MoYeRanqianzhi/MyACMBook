#include "../prelude.h"
#include "../../code/graph-adv/scc.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    for (int r = 0; r < 200; r++) {
        int n = rnd(0, 9);
        vector<vector<int>> g(n);
        vector<vector<char>> reach(n, vector<char>(n));
        for (int i = 0; i < n; i++) reach[i][i] = 1;
        for (int e = n ? rnd(0, 15) : 0; e--;) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            g[u].push_back(v), reach[u][v] = 1;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) reach[i][j] |= reach[i][k] && reach[k][j];
        SCC s(g);
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++) assert((s.comp[u] == s.comp[v]) == (reach[u][v] && reach[v][u]));
        for (int u = 0; u < n; u++)
            for (int v : g[u]) assert(s.comp[u] >= s.comp[v]);
        set<int> ids(s.comp.begin(), s.comp.end());
        assert((int)ids.size() == s.cnt);
    }
}
