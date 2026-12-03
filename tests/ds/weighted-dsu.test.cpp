#include "../prelude.h"
#include "../../code/ds/weighted-dsu.cpp"

int main() {
    mt19937_64 rng(20251203);
    WeightedDSU empty(0);
    assert(empty.p.size() == 1);
    for (int r = 0; r < 200; r++) {
        int n = r % 16 + 1;
        vector<vector<pair<int, ll>>> g(n + 1);
        WeightedDSU d(n);
        auto brute = [&](int s, int t) {
            vector<optional<ll>> delta(n + 1);
            vector<int> q{s};
            delta[s] = 0;
            for (int i = 0; i < (int)q.size(); i++) {
                int u = q[i];
                for (auto [v, w] : g[u]) {
                    if (delta[v]) continue;
                    delta[v] = *delta[u] + w;
                    q.push_back(v);
                }
            }
            return delta[t];
        };
        for (int i = 0; i < 70; i++) {
            int u = 1 + rng() % n, v = 1 + rng() % n;
            auto expected = brute(u, v);
            assert(d.difference(u, v) == expected);
            ll w = expected && i % 3 == 0 ? *expected : (int(rng() % 21) - 10) * 1000000000000LL;
            bool ok = !expected || *expected == w;
            assert(d.merge(u, v, w) == ok);
            if (ok && !expected) {
                g[u].push_back({v, w});
                g[v].push_back({u, -w});
            }
            assert(d.difference(u, v) == brute(u, v));
            assert(d.difference(v, u) == brute(v, u));
        }
    }
}
