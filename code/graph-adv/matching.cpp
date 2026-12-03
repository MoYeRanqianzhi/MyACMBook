vector<int> hopcroft(const vector<vector<int>>& g,int nr) {
    int n=sz(g); vector<int> l(n,-1), r(nr,-1), d(n), cur(n);
    while (true) {
        vector<int> q; int end=INT_MAX; fill(all(d),INT_MAX); fill(all(cur),0);
        for (int u=0; u<n; ++u) if (l[u]<0) d[u]=0, q.push_back(u);
        for (int i=0; i<sz(q); ++i) {
            int u=q[i]; if (d[u]>=end) continue;
            for (int v : g[u]) {
                int w=r[v];
                if (w<0) end=d[u]+1;
                else if (d[w]==INT_MAX) d[w]=d[u]+1, q.push_back(w);
            }
        }
        if (end==INT_MAX) return l;
        auto dfs = [&](auto&& self,int u) -> bool {
            for (int& i=cur[u]; i<sz(g[u]);) {
                int v=g[u][i++], w=r[v];
                if (w<0 ? d[u]+1==end : d[w]==d[u]+1 && self(self,w)) {
                    l[u]=v; r[v]=u; return true;
                }
            }
            d[u]=INT_MAX; return false;
        };
        for (int u=0; u<n; ++u) if (l[u]<0) dfs(dfs,u);
    }
}
