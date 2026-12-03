struct Kuhn {
    int nl, nr, stamp = 0;
    const vector<vector<int>>& g;
    vector<int> matchL, matchR, vis;  // matchL[左] = 右，matchR[右] = 左，没匹配为 -1
    Kuhn(const vector<vector<int>>& g, int nr)
        : nl(g.size()), nr(nr), g(g), matchL(nl, -1), matchR(nr, -1), vis(nr) {}
    bool dfs(int u) {
        for (int v : g[u])
            if (vis[v] != stamp) {
                vis[v] = stamp;
                if (matchR[v] == -1 || dfs(matchR[v]))
                    return matchR[v] = u, matchL[u] = v, true;
            }
        return false;
    }
    int run() {
        int res = 0;
        for (int u = 0; u < nl; u++) stamp++, res += dfs(u);
        return res;
    }
};
