struct KruskalTree {
    int root; vector<vector<int>> child; vector<ll> weight; vector<int> leaves;
    KruskalTree(int n, vector<tuple<ll,int,int>> edges)
        : child(n), weight(n), leaves(n, 1) {
        DSU d(n); vector<int> top(n); iota(all(top), 0);
        sort(all(edges));
        for (auto [w,u,v] : edges) {
            u = d.find(u); v = d.find(v); if (u == v) continue;
            int a = top[u], b = top[v], p = sz(child);
            child.push_back({a,b}); weight.push_back(w);
            leaves.push_back(leaves[a] + leaves[b]);
            d.merge(u,v); top[d.find(u)] = p;
        }
        // 虚根不对应任何一条边：权值记为 LLONG_MAX，子树含全部 n 个点。
        root = sz(child); child.emplace_back();
        weight.push_back(LLONG_MAX); leaves.push_back(n);
        for (int u=0; u<n; ++u) if (d.find(u)==u) child[root].push_back(top[u]);
    }
    int component(int u, ll limit, const LCA& t) const {
        for (int j=t.LOG-1; j>=0; --j) {
            int p=t.up[j][u];
            if (p!=root && weight[p]<=limit) u=p;
        }
        return u;
    }
};
