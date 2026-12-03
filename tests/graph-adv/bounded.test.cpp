#include "../prelude.h"
#include "../../code/graph-adv/dinic.cpp"
#include "../../code/graph-adv/bounded.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 400; ++z) {
        int n = 1 + rng() % 5, m = rng() % 8;
        vector<Bound> e;
        for (int i = 0; i < m; ++i) {
            ll l = rng() % 3;
            e.push_back({int(rng() % n), int(rng() % n), l, l + int(rng() % 3)});
        }
        vector<ll> b(n);
        auto dfs = [&](auto &&self, int i) -> bool {
            if (i == m)
                return all_of(all(b), [](ll x) { return x == 0; });
            auto [u, v, l, r] = e[i];
            for (ll f = l; f <= r; ++f) {
                b[u] -= f;
                b[v] += f;
                bool ok = self(self, i + 1);
                b[u] += f;
                b[v] -= f;
                if (ok)
                    return true;
            }
            return false;
        };
        auto a = circulation(n, e);
        assert(bool(a) == dfs(dfs, 0));
        if (a) {
            for (int i = 0; i < m; ++i) {
                auto [u, v, l, h] = e[i];
                ll f = (*a)[i];
                assert(l <= f && f <= h);
                b[u] -= f;
                b[v] += f;
            }
            assert(all_of(all(b), [](ll x) { return x == 0; }));
        }
    }
}
