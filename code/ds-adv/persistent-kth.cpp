struct PrefixKth {
    struct Node { int l = 0, r = 0, count = 0; };
    vector<Node> t{{}};
    vector<int> root{0}, val;
    int insert(int old, int l, int r, int x) {
        int p = sz(t);
        t.push_back(t[old]);  // 复制旧结点，没走到的那个儿子与旧版本共用
        ++t[p].count;
        if (r - l > 1) {
            int m = midpoint(l, r);
            if (x < m) t[p].l = insert(t[old].l, l, m, x);
            else t[p].r = insert(t[old].r, m, r, x);
        }
        return p;
    }
    PrefixKth(const vector<int>& a) : val(a) {
        sort(all(val)); val.erase(unique(all(val)), val.end());
        for (int x : a) {
            int k = lower_bound(all(val), x) - val.begin();
            root.push_back(insert(root.back(), 0, sz(val), k));
        }
    }
    optional<int> kth(int l, int r, int k) const {
        if (k < 1 || k > r - l) return nullopt;
        int a = root[l], b = root[r], lo = 0, hi = sz(val);
        while (hi - lo > 1) {
            int m = midpoint(lo, hi), x = t[a].l, y = t[b].l;
            int count = t[y].count - t[x].count;
            if (k <= count) a = x, b = y, hi = m;
            else k -= count, a = t[a].r, b = t[b].r, lo = m;
        }
        return val[lo];
    }
};
