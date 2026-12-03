ll inversions(vector<ll>& a) {
    vector<ll> tmp(sz(a));
    auto sortPart = [&](auto& self, int l, int r) -> ll {
        if (r - l < 2) return 0;
        int m = midpoint(l, r);
        ll ans = self(self, l, m) + self(self, m, r);
        int i = l, j = m;
        for (int t = l; t < r; ++t) {
            if (i < m && (j == r || a[i] <= a[j])) tmp[t] = a[i++];
            else {
                tmp[t] = a[j++];
                ans += m - i;  // 左半剩下的数都严格大于取出的右侧元素
            }
        }
        copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
        return ans;
    };
    return sortPart(sortPart, 0, sz(a));
}
