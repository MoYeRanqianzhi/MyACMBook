ll tsp(const vector<vector<ll>>& w) {
    int n = sz(w), end = 1 << n;
    if (n == 1) return 0;
    vector<vector<ll>> d(end, vector<ll>(n, LINF));
    d[1][0] = 0;  // 只访问过起点 0
    for (int s = 1; s < end; s += 2) for (int u = 0; u < n; ++u) {
        if (d[s][u] == LINF) continue;
        for (int v = 1; v < n; ++v) if (!(s >> v & 1) && w[u][v] != LINF) {
            ll& next = d[s | (1 << v)][v];
            next = min(next, d[s][u] + w[u][v]);
        }
    }
    ll ans = LINF;
    for (int u = 1; u < n; ++u) if (d.back()[u] != LINF && w[u][0] != LINF)
        ans = min(ans, d.back()[u] + w[u][0]);
    return ans;
}
