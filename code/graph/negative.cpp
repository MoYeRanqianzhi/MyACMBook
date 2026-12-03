using Arc = tuple<int,int,ll>;
optional<vector<ll>> bellman(int n, const vector<Arc>& edges, int s) {
    vector<ll> d(n,LLONG_MAX); d[s]=0;
    for (int k=1; k<=n; ++k) {
        bool changed=false;
        for (auto [u,v,w] : edges) if (d[u]!=LLONG_MAX && d[u]+w<d[v]) {
            d[v]=d[u]+w; changed=true;
        }
        if (!changed) return d;
    }
    return nullopt;  // 第 n 轮仍有距离变短，说明从源点能到达负环
}
optional<vector<ll>> spfa(const vector<vector<pair<int,ll>>>& g, int s) {
    int n=sz(g); vector<ll> d(n,LLONG_MAX); vector<int> len(n), qflag(n);
    queue<int> q; q.push(s); d[s]=0; qflag[s]=1;
    while (!q.empty()) {
        int u=q.front(); q.pop(); qflag[u]=0;
        for (auto [v,w] : g[u]) if (d[u]+w<d[v]) {
            d[v]=d[u]+w; len[v]=len[u]+1;
            if (len[v]>=n) return nullopt;
            if (!qflag[v]) qflag[v]=1, q.push(v);
        }
    }
    return d;
}
