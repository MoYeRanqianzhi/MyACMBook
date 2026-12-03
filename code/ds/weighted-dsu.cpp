struct WeightedDSU {
    vector<int> p, siz;
    vector<ll> d;  // 到父节点的差：w[x] - w[p[x]]
    WeightedDSU(int n) : p(n + 1), siz(n + 1, 1), d(n + 1) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        if (p[x] == x) return x;
        int y = p[x];
        p[x] = find(y);
        d[x] += d[y];  // 压缩后，差值也要改成到根节点的差。
        return p[x];
    }
    bool merge(int u, int v, ll diff) {  // 加入 w[v] - w[u] = diff
        int a = find(u), b = find(v);
        if (a == b) return d[v] - d[u] == diff;
        // 若 b 挂在 a 下，w[b] - w[a] = diff + d[u] - d[v]。
        ll offset = diff + d[u] - d[v];
        if (siz[a] < siz[b]) swap(a, b), offset = -offset;
        p[b] = a;
        d[b] = offset;
        siz[a] += siz[b];
        return true;
    }
    optional<ll> difference(int u, int v) {
        int a = find(u), b = find(v);
        if (a != b) return nullopt;
        return d[v] - d[u];
    }
};
