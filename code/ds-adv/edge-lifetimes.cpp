vector<bool> timeConnect(int n, const vector<array<int, 4>>& life,
                         const vector<pii>& ask) {
    int q = sz(ask), base = 1;
    while (base < q) base *= 2;
    vector<vector<pii>> seg(2 * base);
    for (auto [l, r, u, v] : life) {  // 一条边的一个有效期 [l,r)
        for (l += base, r += base; l < r; l /= 2, r /= 2) {
            if (l & 1) seg[l++].emplace_back(u, v);
            if (r & 1) seg[--r].emplace_back(u, v);
        }
    }
    RollbackDSU d(n); vector<bool> ans(q);
    auto visit = [&](auto&& self, int p) -> void {
        int snap = d.snapshot();
        for (auto [u, v] : seg[p]) d.merge(u, v);
        if (p < base) { self(self, 2*p); self(self, 2*p+1); }
        else if (p-base < q) {
            auto [u, v] = ask[p-base]; ans[p-base] = d.same(u, v);
        }
        d.rollback(snap);  // 兄弟区间不继承这一段的边
    };
    visit(visit, 1); return ans;
}
