#include "../prelude.h"
#include "../../code/graph/cycle.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 160; ++z) {
        int n = rng() % 8;
        vector<vector<ll>> w(n, vector<ll>(n, LINF));
        optional<ll> b;
        for (int i = 0; i < n; ++i) {
            w[i][i] = 0;
            for (int j = 0; j < i; ++j)
                if (rng() % 2)
                    w[i][j] = w[j][i] = rng() % 15;
        }
        for (int s = 0; s < n; ++s) {
            auto dfs = [&](auto &&self, int u, int mask, ll sum) -> void {
                if (popcount(unsigned(mask)) >= 3 && w[u][s] != LINF) {
                    ll x = sum + w[u][s];
                    if (!b || x < *b)
                        b = x;
                }
                for (int v = 0; v < n; ++v)
                    if (!(mask >> v & 1) && w[u][v] != LINF)
                        self(self, v, mask | 1 << v, sum + w[u][v]);
            };
            dfs(dfs, s, 1 << s, 0);
        }
        assert(minCycle(w) == b);
    }
}
