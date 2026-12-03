optional<vector<int>> euler(int n, const vector<pii>& edges, bool directed) {
    vector<vector<pii>> g(n); vector<int> diff(n), deg(n);
    int s=0;
    for (int i=0; i<sz(edges); ++i) {
        auto [u,v]=edges[i]; g[u].push_back({v,i}); s=u;
        if (!directed) g[v].push_back({u,i});
        ++diff[u]; --diff[v]; ++deg[u]; ++deg[v];
    }
    int plus=0, minus=0;
    for (int i=0; i<n; ++i) {
        if (directed) {
            if (abs(diff[i])>1) return nullopt;
            if (diff[i]==1) ++plus,s=i;
            if (diff[i]==-1) ++minus;
        } else if (deg[i]%2) ++plus,s=i;
    }
    if (directed ? (plus!=minus || plus>1) : (plus!=0 && plus!=2)) return nullopt;
    vector<int> stk{s}, path; vector<char> used(sz(edges));
    while (!stk.empty()) {
        int u=stk.back();
        while (!g[u].empty() && used[g[u].back().second]) g[u].pop_back();
        if (g[u].empty()) { path.push_back(u); stk.pop_back(); }
        else {
            auto [v,i]=g[u].back(); g[u].pop_back(); used[i]=1; stk.push_back(v);
        }
    }
    if (sz(path)!=sz(edges)+1) return nullopt;  // 有边没有走到，它们在另一个连通块里
    reverse(all(path)); return path;
}
