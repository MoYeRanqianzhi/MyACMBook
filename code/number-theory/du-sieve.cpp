// 先抄 sieve、mobius。小参数查表，大参数同时记下两种前缀和。
struct DuSieve {
    vector<ll> ph, mu;
    map<int, pair<ll, ll>> memo;
    DuSieve(int b) : ph(b + 1), mu(b + 1) {
        sieve(b);
        auto v = mobius(minp);
        for (int i = 1; i <= b; i++) {
            ph[i] = ph[i - 1] + phi[i]; mu[i] = mu[i - 1] + v[i];
        }
    }
    pair<ll, ll> sum(int n) {
        if (n < sz(ph)) return {ph[n], mu[n]};
        if (memo.count(n)) return memo[n];
        ll s = (ll)n * (n + 1LL) / 2, t = 1;
        for (ll l = 2, r; l <= n; l = r + 1) {
            int q = n / l; r = n / q;
            auto [a, b] = sum(q);
            s -= (r - l + 1) * a; t -= (r - l + 1) * b;
        }
        return memo[n] = {s, t};
    }
};
