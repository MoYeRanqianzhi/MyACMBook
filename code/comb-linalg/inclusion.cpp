// 统计 1..n 中至少被一个给定正数整除的整数。
ll divisible(ll n, const vector<ll>& a) {
    ll ans = 0;
    auto dfs = [&](auto&& self, int i, ll l, int sign) -> void {
        for (; i < sz(a); i++) {
            ll v = a[i] / gcd(l, a[i]);
            if (l > n / v) continue;  // 最小公倍数已大于 n，交集为空
            ll next = l * v;
            ans += sign * (n / next);
            self(self, i + 1, next, -sign);
        }
    };
    dfs(dfs, 0, 1, 1);
    return ans;
}
