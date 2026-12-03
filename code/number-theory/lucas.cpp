// 先抄 qpow、exgcd 和 trialFactor。质数模 p 时只打 0..p-1 的阶乘表。
ll lucas(ll n, ll k, int p) {
    if (k > n) return 0;
    vector<ll> f(p, 1);
    for (int i = 1; i < p; i++) f[i] = f[i - 1] * i % p;
    ll ans = 1;
    while (k) {
        int a = n % p, b = k % p;
        if (b > a) return 0;
        ll den = f[b] * f[a - b] % p;
        ans = ans * f[a] % p * qpow(den, p - 2, p) % p;
        n /= p; k /= p;
    }
    return ans;
}
ll exLucas(ll n, ll k, int m) {
    if (k > n) return 0;
    vector<ll> rs, ms;
    for (auto [p, e] : trialFactor(m)) {
        int q = 1;
        for (int j = 0; j < e; j++) q *= p;
        vector<ll> pre(q + 1, 1);
        for (int j = 1; j <= q; j++)
            pre[j] = pre[j - 1] * (j % p ? j : 1) % q;
        // 返回去掉全部 p 因子的阶乘，以及被去掉的 p 的个数。
        auto split = [&](ll x) {
            ll unit = 1, v = 0;
            while (x) {
                unit = unit * qpow(pre[q], x / q, q) % q * pre[x % q] % q;
                x /= p; v += x;
            }
            return pair{unit, v};
        };
        auto [a, u] = split(n); auto [b, v] = split(k); auto [c, w] = split(n - k);
        ll r = a * invMod(b * c % q, q) % q * qpow(p, u - v - w, q) % q;
        rs.push_back(r); ms.push_back(q);
    }
    return crt(rs, ms).first;
}
