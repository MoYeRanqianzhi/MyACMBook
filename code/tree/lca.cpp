struct LCA {
    int n, LOG;
    vector<vector<int>> up;
    vector<int> dep;
    LCA(const vector<vector<int>>& g, int root)
        : n(g.size()), LOG(__lg(max(n, 1)) + 1), up(LOG, vector<int>(n, root)), dep(n) {
        vector<int> order{root}, vis(n);  // BFS，不用递归
        vis[root] = 1;
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int v : g[u])
                if (!vis[v])
                    vis[v] = 1, dep[v] = dep[u] + 1, up[0][v] = u, order.push_back(v);
        }
        for (int k = 1; k < LOG; k++)
            for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    }
    int kth(int u, int k) const {  // 要求 k <= dep[u]
        for (int i = 0; i < LOG; i++)
            if (k >> i & 1) u = up[i][u];
        return u;
    }
    int lca(int a, int b) const {
        if (dep[a] < dep[b]) swap(a, b);
        a = kth(a, dep[a] - dep[b]);
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
        return up[0][a];
    }
    int dist(int a, int b) const { return dep[a] + dep[b] - 2 * dep[lca(a, b)]; }
};
