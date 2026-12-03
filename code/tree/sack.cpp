vector<int> subtreeColors(const vector<vector<int>>& g, const vector<int>& color) {
    int n=sz(g); HLD h(g,0); vector<int> at(n), freq(n), ans(n); int kinds=0;
    for (int u=0; u<n; ++u) at[h.pos[u]]=u;
    auto change = [&](int u,int d) {
        int& f=freq[color[u]];
        kinds-=f>0; f+=d; kinds+=f>0;
    };
    auto walk = [&](int u,int d) {
        for (int i=h.pos[u]; i<h.pos[u]+h.siz[u]; ++i) change(at[i],d);
    };
    // 逆着重儿子优先的先序走：轻子树先算完并清空，重子树最后留下。
    for (int i=n-1; i>=0; --i) {
        int u=at[i];
        for (int v : g[u]) if (h.par[v]==u && v!=h.heavy[u]) walk(v,1);
        change(u,1); ans[u]=kinds;
        if (h.top[u]==u) walk(u,-1);
    }
    return ans;
}
