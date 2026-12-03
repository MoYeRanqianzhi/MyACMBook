struct SegTree {
    int n;
    vector<ll> sum, lz;
    SegTree(int n = 0) { init(n); }
    void init(int n_) {
        n = n_;
        sum.assign(4 * n + 4, 0);
        lz.assign(4 * n + 4, 0);
    }
    void apply(int p, int l, int r, ll v) {
        sum[p] += v * (r - l + 1);
        lz[p] += v;
    }
    void push(int p, int l, int r) {
        if (!lz[p]) return;
        int m = (l + r) / 2;
        apply(2 * p, l, m, lz[p]);
        apply(2 * p + 1, m + 1, r, lz[p]);
        lz[p] = 0;
    }
    void add(int ql, int qr, ll v, int p, int l, int r) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) return apply(p, l, r, v);
        push(p, l, r);
        int m = (l + r) / 2;
        add(ql, qr, v, 2 * p, l, m);
        add(ql, qr, v, 2 * p + 1, m + 1, r);
        sum[p] = sum[2 * p] + sum[2 * p + 1];
    }
    ll query(int ql, int qr, int p, int l, int r) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return sum[p];
        push(p, l, r);
        int m = (l + r) / 2;
        return query(ql, qr, 2 * p, l, m) + query(ql, qr, 2 * p + 1, m + 1, r);
    }
    void add(int l, int r, ll v) { add(l, r, v, 1, 1, n); }
    ll query(int l, int r) { return query(l, r, 1, 1, n); }
};
