struct HLD {
    int n;
    vector<int> par, dep, heavy, top, pos, siz;
    HLD(const vector<vector<int>>& g, int root)
        : n(g.size()), par(n, -1), dep(n), heavy(n, -1), top(n), pos(n), siz(n, 1) {
        vector<int> order{root};  // BFS 序，不用递归
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int v : g[u])
                if (v != par[u]) par[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
        }
        for (int i = (int)order.size() - 1; i > 0; i--) {
            int u = order[i], p = par[u];
            siz[p] += siz[u];
            if (heavy[p] == -1 || siz[u] > siz[heavy[p]]) heavy[p] = u;
        }
        int timer = 0;
        vector<int> stk{root};
        while (!stk.empty()) {
            int h = stk.back();
            stk.pop_back();
            for (int u = h; u != -1; u = heavy[u]) {  // 沿重链往下编号
                top[u] = h, pos[u] = timer++;
                for (int v : g[u])
                    if (v != par[u] && v != heavy[u]) stk.push_back(v);
            }
        }
    }
    int lca(int u, int v) const {
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) swap(u, v);
            u = par[top[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }
    vector<pair<int, int>> path(int u, int v) const {
        vector<pair<int, int>> res;
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) swap(u, v);
            res.push_back({pos[top[u]], pos[u]});
            u = par[top[u]];
        }
        if (dep[u] > dep[v]) swap(u, v);
        res.push_back({pos[u], pos[v]});
        return res;
    }
};
