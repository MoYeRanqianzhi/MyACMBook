// 要先抄 qpow。样点在 0..d 处；不求系数，直接算出多项式在 x 处的值。
ll interpolate(const vector<ll>& y, ll x) {
    int d = sz(y)-1; x %= MOD; if (x < 0) x += MOD;
    if (x <= d) return y[x];
    vector<ll> pre(d+2,1), inv(d+1,1);
    for (int i = 0; i <= d; i++) pre[i+1] = pre[i]*(x-i) % MOD;
    for (int i = 1; i <= d; i++) inv[i] = inv[i-1]*i % MOD;
    inv[d] = qpow(inv[d],MOD-2);
    for (int i = d; i; i--) inv[i-1] = inv[i]*i % MOD;
    ll suf = 1, ans = 0;
    for (int i = d; i >= 0; i--) {
        ll term = y[i]*pre[i] % MOD * suf % MOD * inv[i] % MOD * inv[d-i] % MOD;
        ans = (ans + ((d-i)%2 ? -term : term)) % MOD;
        suf = suf*(x-i) % MOD;
    }
    return (ans+MOD) % MOD;
}
