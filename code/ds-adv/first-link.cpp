vector<int> firstLink(int n, const vector<pii>& edge, const vector<pii>& ask) {
    int m = sz(edge), q = sz(ask);
    vector<int> lo(q,-1), hi(q,m+1);
    while (true) {
        vector<vector<int>> at(m+1); bool more = false;
        for (int i=0; i<q; ++i) if (hi[i]-lo[i]>1) {
            at[midpoint(lo[i],hi[i])].push_back(i); more = true;
        }
        if (!more) return hi;
        DSU d(n);  // 每一轮都从空图开始逐条加边，加到第 k 条时判定中点为 k 的所有询问
        for (int k=0; k<=m; ++k) {
            if (k) d.merge(edge[k-1].first,edge[k-1].second);
            for (int i : at[k]) {
                auto [u,v] = ask[i];
                if (d.same(u,v)) hi[i]=k; else lo[i]=k;
            }
        }
    }
}
