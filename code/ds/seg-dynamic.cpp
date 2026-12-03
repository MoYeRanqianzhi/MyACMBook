struct DynamicSum {
    struct Node { int left = 0, right = 0; ll sum = 0; };
    ll lo, hi;
    vector<Node> t;  // 编号 0 表示不存在的子树（全为 0），编号 1 是根。
    DynamicSum(ll lo, ll hi) : lo(lo), hi(hi), t(2) {}
    int add(int p, ll l, ll r, ll x, ll v) {
        if (p == 0) {
            p = t.size();
            t.push_back(Node{});
        }
        t[p].sum += v;
        if (l != r) {
            ll m = l + (r - l) / 2;
            // 新建结点可能让 vector 扩容、移动已有结点，所以只保存编号，不保存引用。
            if (x <= m) t[p].left = add(t[p].left, l, m, x, v);
            else t[p].right = add(t[p].right, m + 1, r, x, v);
        }
        return p;
    }
    ll query(int p, ll l, ll r, ll ql, ll qr) const {
        if (p == 0 || r < ql || qr < l) return 0;
        if (ql <= l && r <= qr) return t[p].sum;
        ll m = l + (r - l) / 2;
        return query(t[p].left, l, m, ql, qr) + query(t[p].right, m + 1, r, ql, qr);
    }
    void add(ll x, ll v) { add(1, lo, hi, x, v); }
    ll query(ll l, ll r) const { return query(1, lo, hi, l, r); }
};
