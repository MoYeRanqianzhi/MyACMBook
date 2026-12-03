struct RollbackDSU {
    vector<int> p, siz, history;
    RollbackDSU(int n) : p(n + 1), siz(n + 1, 1) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) const {
        // 不能压缩路径：回滚只恢复合并时改动的那一个父指针。
        while (x != p[x]) x = p[x];
        return x;
    }
    bool merge(int u, int v) {
        u = find(u), v = find(v);
        if (u == v) return false;
        if (siz[u] < siz[v]) swap(u, v);
        p[v] = u;
        siz[u] += siz[v];
        history.push_back(v);
        return true;
    }
    int snapshot() const { return history.size(); }
    void rollback(int time) {
        while ((int)history.size() > time) {
            int v = history.back();
            history.pop_back();
            // 比它晚的合并都已撤销，此时 p[v] 就是合并时 v 被挂到的根。
            siz[p[v]] -= siz[v];
            p[v] = v;
        }
    }
    bool same(int u, int v) const { return find(u) == find(v); }
    int size(int x) const { return siz[find(x)]; }
};
