vector<int> shortestCount(const vector<vector<pair<int,ll>>>& g, int s) {
    auto d = dijkstra(g, s); vector<int> order(sz(g)), ways(sz(g));
    iota(all(order), 0);
    sort(all(order), [&](int u, int v) { return d[u] < d[v]; });
    ways[s] = 1;
    for (int u : order) {
        if (d[u] == LLONG_MAX) break;
        for (auto [v,w] : g[u]) if (d[u] + w == d[v]) {
            ways[v] += ways[u];  // 按最后一条边分别计数，平行边各算一次
            if (ways[v] >= MOD) ways[v] -= MOD;
        }
    }
    return ways;
}
