ll floorSum(int n) {
    ll ans = 0;
    for (ll l = 1, r; l <= n; l = r + 1) {
        ll q = n / l;
        r = n / q;  // 闭区间 [l,r] 中的商都是 q
        ans += (r - l + 1) * q;
    }
    return ans;
}
// pref 是 mu 的前缀和，至少算到 min(n,m)。
ll coprimePairs(int n, int m, const vector<ll>& pref) {
    ll ans = 0;
    for (ll l = 1, r; l <= min(n, m); l = r + 1) {
        ll a = n / l, b = m / l;
        r = min(n / a, m / b);
        ans += (pref[r] - pref[l - 1]) * a * b;
    }
    return ans;
}
