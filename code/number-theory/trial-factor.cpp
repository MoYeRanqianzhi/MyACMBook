vector<pair<ll, int>> trialFactor(ll n) {
    vector<pair<ll, int>> f;
    for (ll p = 2; p <= n / p; p++) if (n % p == 0) {
        int e = 0;
        do { n /= p; ++e; } while (n % p == 0);
        f.emplace_back(p, e);
    }
    if (n > 1) f.emplace_back(n, 1);
    return f;
}
pair<ll, ll> divisorStats(ll n) {
    ll cnt = 1, sum = 1;
    for (auto [p, e] : trialFactor(n)) {
        ll s = 1;
        for (int i = 0; i < e; i++) s = s * p + 1;
        cnt *= e + 1; sum *= s;
    }
    return {cnt, sum};
}
