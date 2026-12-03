struct Runs {
    int n;
    map<int,ll> s;  // 键是每段的左端点，值是这一段的值。键 n 是哨兵，不属于任何一段
    Runs(int n, ll v) : n(n), s{{0,v},{n,0}} {}
    auto split(int x) { return s.emplace(x,prev(s.upper_bound(x))->second).first; }
    void assign(int l, int r, ll x) {
        if (l == r) return;
        auto end = split(r), begin = split(l);
        s.erase(begin,end); auto p = s.emplace(l,x).first;
        if (r < n && end->second == x) s.erase(end);
        if (p != s.begin() && prev(p)->second == x) s.erase(p);
    }
    ll sum(int l, int r) const {
        ll ans = 0;
        for (auto p = prev(s.upper_bound(l)); l < r; ++p) {
            int end = min(r,next(p)->first);
            ans += (end-l)*p->second; l = end;
        }
        return ans;
    }
};
