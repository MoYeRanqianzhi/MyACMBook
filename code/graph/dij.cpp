vector<ll> dijkstra(const vector<vector<pair<int, ll>>>& g, int s) {
    vector<ll> d(g.size(), LLONG_MAX);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    pq.emplace(d[s] = 0, s);
    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du > d[u]) continue;
        for (auto [v, w] : g[u])
            if (du + w < d[v]) pq.emplace(d[v] = du + w, v);
    }
    return d;
}
