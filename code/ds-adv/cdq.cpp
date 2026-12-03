struct Event { int x, y, id; ll w; };  // id 为 -1 表示加点事件，否则 id 是询问的编号
vector<ll> dominance(vector<Event> e, int ny, int queries) {
    BIT<ll> bit(ny); vector<ll> ans(queries);
    auto cmp = [](const Event& a, const Event& b) { return a.x < b.x; };
    auto rec = [&](auto&& self, int l, int r) -> void {
        if (r-l < 2) return;
        int m = midpoint(l,r); self(self,l,m); self(self,m,r);
        // 递归返回后，两半各自已按 x 排好序。这里只统计左半的加点对右半询问的贡献。
        int i = l;
        for (int j=m; j<r; ++j) if (e[j].id >= 0) {
            while (i<m && e[i].x<=e[j].x) {
                if (e[i].id == -1) bit.add(e[i].y,e[i].w);
                ++i;
            }
            ans[e[j].id] += bit.sum(e[j].y);
        }
        for (int j=l; j<i; ++j) if (e[j].id == -1) bit.add(e[j].y,-e[j].w);
        inplace_merge(e.begin()+l,e.begin()+m,e.begin()+r,cmp);
    };
    rec(rec,0,sz(e)); return ans;
}
