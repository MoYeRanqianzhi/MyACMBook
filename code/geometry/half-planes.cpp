// 从有界凸多边形开始，逐条保留 a→b 左边的部分。只需要正面积的交集。
vector<D> halfPlanes(vector<D> p, const vector<pair<D,D>>& lines) {
    for (auto [a,b] : lines) {
        vector<D> q;
        D u = (b-a) / abs(b-a);
        for (int i = 0, n = sz(p); i < n; i++) {
            D s = p[i], t = p[(i+1) % n];
            R ds = det(u, s-a), dt = det(u, t-a);
            int x = sgn(ds), y = sgn(dt);
            if (x >= 0) q.push_back(s);
            // 端点落在边界上时，由上面一行收录，不再添同一个交点。
            if (x*y < 0) q.push_back(s + (t-s) * (ds / (ds-dt)));
        }
        p.swap(q);
        if (sz(p) < 3) return {};
    }
    return p;
}
