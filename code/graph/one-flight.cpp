pair<ll, ll> oneFlight(int n, const vector<tuple<int, int, ll>>& roads,
                       const vector<pii>& flights, int s, int t) {
    vector<vector<pair<int, ll>>> g(2 * n);
    for (auto [u, v, w] : roads) {
        for (int base : {0, n}) {
            g[base + u].emplace_back(base + v, w);
            g[base + v].emplace_back(base + u, w);
        }
    }
    for (auto [u, v] : flights) g[u].emplace_back(n + v, 0);
    auto d = dijkstra(g, s);  // 起点在还没有乘过飞机的那一层
    return {d[t], d[n + t]};
}
