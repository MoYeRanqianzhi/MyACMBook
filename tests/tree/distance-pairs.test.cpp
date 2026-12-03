#include "../prelude.h"
#include "../../code/tree/distance-pairs.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 0; n < 35; ++n) {
        vector<vector<int>> g(n);
        vector<ll> cnt(n + 2);
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            g[i].push_back(p);
            g[p].push_back(i);
        }
        for (int s = 0; s < n; ++s) {
            vector<int> q{s}, d(n, -1);
            d[s] = 0;
            for (int i = 0; i < n; ++i)
                for (int v : g[q[i]])
                    if (d[v] < 0)
                        d[v] = 1 + d[q[i]], q.push_back(v);
            for (int v = 0; v < s; ++v)
                ++cnt[d[v]];
        }
        for (int k = 0; k <= n + 1; ++k)
            assert(distancePairs(g, k) == cnt[k]);
    }
}
