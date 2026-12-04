#include "../prelude.h"
#include "../../code/graph/dij.cpp"
#include "../../code/graph/one-flight.cpp"

int main() {
    mt19937 rng(20261204);
    using Dist = pair<ll, ll>;
    assert(oneFlight(1, {}, {}, 0, 0) == Dist(0, LLONG_MAX));
    assert(oneFlight(3, {{0, 1, 2}, {1, 2, 10}}, {{0, 1}, {1, 2}}, 0, 2)
           == Dist(12, 2));
    assert(oneFlight(3, {{0, 1, 2000000000}, {1, 2, 2000000000}}, {}, 0, 2)
           == Dist(4000000000LL, LLONG_MAX));
    for (int rep = 0; rep < 350; ++rep) {
        int n = 1 + rng() % 7, s = rng() % n, t = rng() % n;
        vector<vector<ll>> d(n, vector<ll>(n, LINF));
        for (int i = 0; i < n; ++i) d[i][i] = 0;
        vector<tuple<int, int, ll>> roads;
        vector<pii> flights;
        for (int i = rng() % 22; i > 0; --i) {
            int u = rng() % n, v = rng() % n;
            ll w = rng() % 15;
            roads.emplace_back(u, v, w);
            d[u][v] = d[v][u] = min(d[u][v], w);
        }
        for (int i = rng() % 10; i > 0; --i) flights.emplace_back(rng() % n, rng() % n);
        for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v) d[u][v] = min(d[u][v], d[u][k] + d[k][v]);
        ll best = LLONG_MAX;
        for (auto [u, v] : flights) if (d[s][u] < LINF && d[v][t] < LINF)
            best = min(best, d[s][u] + d[v][t]);
        Dist expected(d[s][t] == LINF ? LLONG_MAX : d[s][t], best);
        assert(oneFlight(n, roads, flights, s, t) == expected);
    }
}
