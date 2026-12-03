#include "../prelude.h"
#include "../../code/graph-adv/dinic.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    for (int r = 0; r < 200; r++) {
        int n = rnd(2, 7), s = 0, t = n - 1;
        Dinic d(n);
        vector<array<ll, 3>> es;
        for (int e = rnd(0, 14); e--;) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            ll c = rnd(0, 10);
            if (u == v) continue;
            d.add(u, v, c);
            es.push_back({u, v, c});
        }
        ll best = LLONG_MAX;  // 暴力最小割
        for (int mask = 0; mask < (1 << n); mask++) {
            if (!(mask >> s & 1) || (mask >> t & 1)) continue;
            ll cut = 0;
            for (auto [u, v, c] : es)
                if ((mask >> u & 1) && !(mask >> v & 1)) cut += c;
            best = min(best, cut);
        }
        assert(d.flow(s, t) == best);
        assert(d.flow(s, t) == 0);
    }
}
