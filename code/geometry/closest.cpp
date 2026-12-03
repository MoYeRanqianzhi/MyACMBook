ll closest2(vector<Pt> p) {
    if (sz(p) < 2) return -1;
    sort(all(p));
    vector<Pt> tmp(sz(p));
    ll best = LLONG_MAX;
    auto byY = [](Pt a, Pt b) { return a.y < b.y; };
    auto rec = [&](auto&& self, int l, int r) -> void {
        if (r-l < 2) return;
        int m = l + (r-l)/2;
        ll x = p[m].x;  // 先记下分割线的横坐标：递归返回后，两半都已改为按 y 排序。
        self(self, l, m); self(self, m, r);
        merge(p.begin()+l, p.begin()+m, p.begin()+m, p.begin()+r,
              tmp.begin()+l, byY);
        copy(tmp.begin()+l, tmp.begin()+r, p.begin()+l);
        int k = l;
        for (int i = l; i < r; i++) {
            ll dx = p[i].x-x;
            if (dx*dx >= best) continue;
            for (int j = k-1; j >= l; j--) {
                ll dy = p[i].y-tmp[j].y;
                if (dy*dy >= best) break;
                Pt d = p[i]-tmp[j];
                best = min(best, dot(d,d));
            }
            tmp[k++] = p[i];
        }
    };
    rec(rec, 0, sz(p));
    return best;
}
