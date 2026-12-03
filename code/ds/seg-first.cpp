struct FirstGE {
    int n;
    vector<ll> mx;
    FirstGE(int n) : n(n), mx(4 * n + 4) {}
    void set(int p, int l, int r, int i, ll v) {
        if (l == r) return void(mx[p] = v);
        int m = l + (r - l) / 2;
        if (i <= m) set(p * 2, l, m, i, v);
        else set(p * 2 + 1, m + 1, r, i, v);
        mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
    }
    int first(int p, int l, int r, int ql, int qr, ll x) const {
        // 不相交或区间内连最大值都不够，无需再往下找。
        if (qr < l || r < ql || mx[p] < x) return -1;
        if (l == r) return l;
        int m = l + (r - l) / 2;
        int i = first(p * 2, l, m, ql, qr, x);
        if (i != -1) return i;
        return first(p * 2 + 1, m + 1, r, ql, qr, x);
    }
    void set(int i, ll v) { set(1, 1, n, i, v); }
    int first(int l, int r, ll x) const { return first(1, 1, n, l, r, x); }
};
