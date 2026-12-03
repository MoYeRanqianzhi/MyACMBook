struct Dinic {
    struct E {
        int to;
        ll cap;
    };
    int n;
    vector<E> e;
    vector<vector<int>> g;
    vector<int> cur, h;
    Dinic(int n) : n(n), g(n) {}
    int add(int u, int v, ll c) {
        g[u].push_back(e.size()), e.push_back({v, c});
        g[v].push_back(e.size()), e.push_back({u, 0});
        return e.size() - 2;
    }
    bool bfs(int s, int t) {
        h.assign(n, -1);
        queue<int> q;
        q.push(s), h[s] = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i : g[u])
                if (e[i].cap > 0 && h[e[i].to] == -1)
                    h[e[i].to] = h[u] + 1, q.push(e[i].to);
        }
        return h[t] != -1;
    }
    ll dfs(int u, int t, ll f) {
        if (u == t) return f;
        ll r = f;
        for (int& i = cur[u]; i < (int)g[u].size(); i++) {
            int j = g[u][i], v = e[j].to;
            if (e[j].cap > 0 && h[v] == h[u] + 1) {
                ll a = dfs(v, t, min(r, e[j].cap));
                e[j].cap -= a, e[j ^ 1].cap += a, r -= a;
                if (!r) return f;
            }
        }
        return f - r;
    }
    ll flow(int s, int t) {
        ll ans = 0;
        while (bfs(s, t)) cur.assign(n, 0), ans += dfs(s, t, LLONG_MAX);
        return ans;
    }
};
