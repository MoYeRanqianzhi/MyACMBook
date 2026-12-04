ll targetSubarrays(const vector<ll>& a, ll k) {
    unordered_map<ll, ll> freq{{0, 1}};  // 空前缀是从下标 0 开始的区间的左端点
    ll p = 0, ans = 0;
    for (ll x : a) {
        p += x;
        ans += freq[p - k];
        ++freq[p];
    }
    return ans;
}
