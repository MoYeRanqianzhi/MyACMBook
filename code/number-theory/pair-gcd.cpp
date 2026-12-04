vector<ll> pairGcd(const vector<int>& a, int m) {
    vector<ll> freq(m + 1), exact(m + 1);
    for (int x : a) ++freq[x];
    for (int d = m; d >= 1; --d) {
        ll cnt = freq[d], remove = 0;
        for (ll j = 2LL * d; j <= m; j += d) {
            cnt += freq[j];
            remove += exact[j];  // gcd 是 d 的更大倍数的数对已经算过了
        }
        exact[d] = cnt * (cnt - 1) / 2 - remove;
    }
    return exact;
}
