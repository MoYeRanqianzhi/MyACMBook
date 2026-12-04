ll subsetCount(const vector<ll>& a, ll target) {
    auto sums = [&](int l, int r) {
        vector<ll> s{0};  // 先只计空集，再把每个旧和各复制一份，加上新元素
        s.reserve(size_t{1} << (r - l));
        for (int i = l; i < r; ++i)
            for (int j = sz(s) - 1; j >= 0; --j) s.push_back(s[j] + a[i]);
        return s;
    };
    int m = sz(a) / 2;
    auto left = sums(0, m), right = sums(m, sz(a));
    sort(all(right));
    ll ans = 0;
    for (ll x : left) {
        auto [l, r] = ranges::equal_range(right, target - x);
        ans += r - l;
    }
    return ans;
}
