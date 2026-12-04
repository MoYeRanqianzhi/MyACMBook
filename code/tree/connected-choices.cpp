vector<ll> connectedChoices(const vector<vector<int>>& g, int mod) {
    TreeOrder t(g,0); int n=sz(g); vector<ll> down(n,1%mod), up(n), ans(n);
    for (int i=n-1; i>0; --i) {
        int v=t.order[i], u=t.par[v];
        down[u]=down[u]*(1+down[v])%mod;
    }
    for (int u : t.order) {
        int m=sz(g[u]); vector<ll> pre(m+1,1%mod); ll suf=1%mod;
        auto factor = [&](int v) { return 1+(v==t.par[u] ? up[u] : down[v]); };
        for (int i=0; i<m; ++i) pre[i+1]=pre[i]*factor(g[u][i])%mod;
        ans[u]=pre[m];
        for (int i=m-1; i>=0; --i) {
            int v=g[u][i];
            if (v!=t.par[u]) up[v]=pre[i]*suf%mod;  // 排除儿子 v 自己的贡献
            suf=suf*factor(v)%mod;
        }
    }
    return ans;
}
