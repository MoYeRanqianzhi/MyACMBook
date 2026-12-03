vector<ll> pathCount(const HLD& h, const vector<pii>& paths, bool edges) {
    vector<ll> d(h.n); vector<int> at(h.n);
    for (auto [u,v] : paths) {
        int c=h.lca(u,v); ++d[u]; ++d[v]; --d[c];
        if (edges) --d[c];
        else if (h.par[c]!=-1) --d[h.par[c]];
    }
    for (int u=0; u<h.n; ++u) at[h.pos[u]]=u;
    for (int i=h.n-1; i>0; --i) {
        int u=at[i]; d[h.par[u]]+=d[u];  // 子孙编号更大，贡献先到父亲再往上走
    }
    return d;
}
