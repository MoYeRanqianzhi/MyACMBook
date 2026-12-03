ll treePack(const vector<int>& parent, const vector<int>& w,
            const vector<ll>& v, int cap) {
    int n = sz(w);
    vector<vector<ll>> f(n + 1, vector<ll>(cap + 1, -LINF));
    f[n][0] = 0;  // 虚根不花容量，所有独立的根都挂在它下面
    for (int u = 0; u < n; ++u) if (w[u] <= cap) f[u][w[u]] = v[u];
    for (int u = n - 1; u >= 0; --u) {
        auto& p = f[parent[u] == -1 ? n : parent[u]];
        for (int j = cap; j >= 0; --j) {
            if (p[j] == -LINF) continue;
            for (int k = 1; k <= cap - j; ++k) if (f[u][k] != -LINF)
                p[j + k] = max(p[j + k], p[j] + f[u][k]);
        }
    }
    return *max_element(all(f[n]));
}
