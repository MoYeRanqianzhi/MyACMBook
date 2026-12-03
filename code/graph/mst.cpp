optional<ll> kruskal(int n, vector<tuple<ll,int,int>> edges) {
    sort(all(edges)); DSU d(n); ll sum=0; int used=0;
    for (auto [w,u,v] : edges) if (d.merge(u,v)) sum+=w, ++used;
    if (used!=n-1) return nullopt;
    return sum;
}
optional<ll> prim(const vector<vector<pair<int,ll>>>& g) {
    vector<char> used(sz(g)); int count=0; ll sum=0;
    priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> q;
    q.emplace(0,0);  // 第一个点不用边，其余点各计入一次把它接到已选集合上的边权
    while (!q.empty()) {
        auto [w,u]=q.top(); q.pop();
        if (used[u]) continue;
        used[u]=1; ++count; sum+=w;
        for (auto [v,c] : g[u]) if (!used[v]) q.emplace(c,v);
    }
    if (count!=sz(g)) return nullopt;
    return sum;
}
