struct MCMF {
    struct E {
        int to;
        ll cap, cost;
    };
    int n;
    vector<E> e;
    vector<vector<int>> g;
    vector<ll> dis;
    vector<int> pre;
    vector<char> inq;
    MCMF(int n) : n(n), g(n) {}
    void add(int u, int v, ll cap, ll cost) {
        g[u].push_back(e.size()), e.push_back({v, cap, cost});
        g[v].push_back(e.size()), e.push_back({u, 0, -cost});
    }
    bool spfa(int s, int t) {
        dis.assign(n, LLONG_MAX), pre.assign(n, -1), inq.assign(n, 0);
        deque<int> q{s};
        dis[s] = 0, inq[s] = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop_front(), inq[u] = 0;
            for (int i : g[u]) {
                int v = e[i].to;
                if (e[i].cap > 0 && dis[u] + e[i].cost < dis[v]) {
                    dis[v] = dis[u] + e[i].cost, pre[v] = i;
                    if (!inq[v]) inq[v] = 1, q.push_back(v);
                }
            }
        }
        return dis[t] != LLONG_MAX;
    }
    pair<ll, ll> run(int s, int t) {
        ll flow = 0, cost = 0;
        while (spfa(s, t)) {
            ll f = LLONG_MAX;
            for (int v = t; v != s; v = e[pre[v] ^ 1].to) f = min(f, e[pre[v]].cap);
            for (int v = t; v != s; v = e[pre[v] ^ 1].to)
                e[pre[v]].cap -= f, e[pre[v] ^ 1].cap += f;
            flow += f, cost += f * dis[t];
        }
        return {flow, cost};
    }
};
