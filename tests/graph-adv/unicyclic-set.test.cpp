#include "../prelude.h"
#include "../../code/graph-adv/unicyclic-set.cpp"

int main() {
    mt19937 rng(94723);
    for (int t = 0; t < 220; ++t) {
        int n = 3 + rng() % 9, k = 3 + rng() % (n - 2);
        vector<vector<int>> g(n);
        vector<pii> e;
        auto edge = [&](int u, int v) {
            g[u].push_back(v);
            g[v].push_back(u);
            e.emplace_back(u, v);
        };
        for (int i = 0; i < k; ++i)
            edge(i, (i + 1) % k);
        for (int i = k; i < n; ++i)
            edge(i, rng() % i);
        vector<ll> w(n);
        for (ll &x : w)
            x = (int(rng() % 13) - 6) * 1000000000LL;
        ll want = 0;
        for (int s = 0; s < (1 << n); ++s) {
            bool ok = true;
            for (auto [u, v] : e)
                if ((s >> u & 1) && (s >> v & 1))
                    ok = false;
            if (ok) {
                ll v = 0;
                for (int i = 0; i < n; ++i)
                    if (s >> i & 1)
                        v += w[i];
                want = max(want, v);
            }
        }
        assert(ringIndependent(g, w) == want);
    }
}
