struct SCC {
    int n, cnt = 0, timer = 0;
    vector<int> dfn, low, comp, stk;
    vector<char> inStk;
    const vector<vector<int>>& g;
    SCC(const vector<vector<int>>& g)
        : n(g.size()), dfn(n, -1), low(n), comp(n, -1), inStk(n), g(g) {
        for (int i = 0; i < n; i++)
            if (dfn[i] == -1) dfs(i);
    }
    void dfs(int u) {
        dfn[u] = low[u] = timer++;
        stk.push_back(u), inStk[u] = 1;
        for (int v : g[u]) {
            if (dfn[v] == -1) dfs(v), low[u] = min(low[u], low[v]);
            else if (inStk[v]) low[u] = min(low[u], dfn[v]);
        }
        if (low[u] == dfn[u]) {
            int v;
            do v = stk.back(), stk.pop_back(), inStk[v] = 0, comp[v] = cnt;
            while (v != u);
            cnt++;
        }
    }
};
