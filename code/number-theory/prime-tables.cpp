vector<bool> eratosthenes(int n) {
    vector<bool> prime(n + 1, true);
    prime[0] = false;
    if (n) prime[1] = false;
    for (int p = 2; p <= n / p; p++) if (prime[p])
        // p 的倍数中，比 p*p 小的合数已有更小的质因子。
        for (ll j = (ll)p * p; j <= n; j += p) prime[j] = false;
    return prime;
}
vector<int> mobius(const vector<int>& minp) {
    vector<int> mu(sz(minp));
    if (sz(mu) > 1) mu[1] = 1;
    for (int i = 2; i < sz(mu); i++) {
        int p = minp[i], q = i / p;
        mu[i] = q % p == 0 ? 0 : -mu[q];
    }
    return mu;
}
