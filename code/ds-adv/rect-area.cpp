ll unionArea(const vector<array<int,4>>& rect) {
    vector<array<int,4>> ev; vector<int> y;
    for (auto [l,b,r,t] : rect) if (l < r && b < t) {
        ev.push_back({l,b,t,1}); ev.push_back({r,b,t,-1});
        y.push_back(b); y.push_back(t);
    }
    if (ev.empty()) return 0;
    sort(all(ev)); sort(all(y)); y.erase(unique(all(y)),y.end());
    int n = sz(y)-1;
    vector<int> cover(4*n); vector<ll> len(4*n);
    auto update = [&](auto&& self, int p, int l, int r, int a, int b, int d) -> void {
        if (b <= l || r <= a) return;
        if (a <= l && r <= b) cover[p] += d;
        else {
            int m = midpoint(l,r);
            self(self,2*p,l,m,a,b,d); self(self,2*p+1,m,r,a,b,d);
        }
        // 整段被覆盖时也保留儿子的数据：覆盖次数减回 0 后，要用儿子的长度重新计算。
        if (cover[p]) len[p] = ll(y[r])-y[l];
        else len[p] = r-l == 1 ? 0 : len[2*p]+len[2*p+1];
    };
    ll area = 0, prev = ev.front()[0];
    for (auto [x,b,t,d] : ev) {
        area += (x-prev)*len[1]; prev = x;
        int l = lower_bound(all(y),b)-y.begin(), r = lower_bound(all(y),t)-y.begin();
        update(update,1,0,n,l,r,d);
    }
    return area;
}
