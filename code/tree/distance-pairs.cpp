ll distancePairs(const vector<vector<int>>& g,int k) {
    int n=sz(g); if (k<=0 || k>=n) return 0;
    vector<char> dead(n); vector<int> par(n), size(n), freq(k+1), todo{0}; ll ans=0;
    while (!todo.empty()) {
        int s=todo.back(); todo.pop_back(); vector<int> ord{s}; par[s]=-1;
        for (int i=0; i<sz(ord); ++i) {
            int u=ord[i]; size[u]=1;
            for (int v : g[u]) if (!dead[v] && v!=par[u]) par[v]=u, ord.push_back(v);
        }
        int c=s;
        for (int i=sz(ord)-1; i>=0; --i) {
            int u=ord[i], big=sz(ord)-size[u];
            for (int v : g[u]) if (!dead[v] && par[v]==u) big=max(big,size[v]);
            if (2*ll(big)<=sz(ord)) c=u;
            if (u!=s) size[par[u]]+=size[u];
        }
        dead[c]=1; freq[0]=1; vector<int> touched{0};
        for (int v : g[c]) if (!dead[v]) {
            todo.push_back(v); vector<array<int,3>> a{{v,c,1}};
            for (int i=0; i<sz(a); ++i) {
                auto [u,p,d]=a[i]; ans+=freq[k-d];
                if (d<k) for (int w : g[u]) if (!dead[w] && w!=p)
                    a.push_back({w,u,d+1});
            }
            // 整棵子树都查完再登记，否则同一棵子树里的两个点会被误算成经过重心的点对。
            for (auto [u,p,d] : a) { if (!freq[d]) touched.push_back(d); ++freq[d]; }
        }
        for (int d : touched) freq[d]=0;
    }
    return ans;
}
