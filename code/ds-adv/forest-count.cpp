struct CountForest {
    struct Node { int l = 0, r = 0, sum = 0; };
    vector<Node> t{{}};
    int node() { t.emplace_back(); return sz(t)-1; }
    void pull(int p) { t[p].sum = t[t[p].l].sum + t[t[p].r].sum; }
    int add(int p, int l, int r, int x) {
        if (!p) p = node();
        if (l+1 == r) { ++t[p].sum; return p; }
        int m = midpoint(l,r);
        if (x < m) t[p].l = add(t[p].l,l,m,x);
        else t[p].r = add(t[p].r,m,r,x);
        pull(p); return p;
    }
    int join(int a, int b) {
        if (!a || !b) return a ? a : b;
        t[a].sum += t[b].sum;
        t[a].l = join(t[a].l,t[b].l); t[a].r = join(t[a].r,t[b].r);
        return a;  // b 的结点有一部分已经接进 a，之后不能再把 b 当作一棵单独的树使用
    }
    // 返回两个根：值小于 x 的留在前一棵，其余的分到后一棵。空树的根是 0。
    pii split(int p, int l, int r, int x) {
        if (!p || r <= x) return {p,0};
        if (x <= l) return {0,p};
        int q = node(), m = midpoint(l,r);
        auto [a,b] = split(t[p].l,l,m,x);
        auto [c,d] = split(t[p].r,m,r,x);
        t[p].l=a; t[p].r=c; t[q].l=b; t[q].r=d;
        pull(p); pull(q);
        return {t[p].sum ? p : 0, t[q].sum ? q : 0};
    }
};
