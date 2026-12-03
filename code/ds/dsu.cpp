struct DSU {
    vector<int> f, siz;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        f.resize(n + 1);
        iota(f.begin(), f.end(), 0);
        siz.assign(n + 1, 1);
    }
    int find(int x) {
        while (f[x] != x) x = f[x] = f[f[x]];
        return x;
    }
    bool same(int a, int b) { return find(a) == find(b); }
    bool merge(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (siz[a] < siz[b]) swap(a, b);
        f[b] = a;
        siz[a] += siz[b];
        return true;
    }
    int size(int x) { return siz[find(x)]; }
};
