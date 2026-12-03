ll mergeCost(const vector<ll>& a) {
    int n = sz(a);
    if (!n) return 0;
    vector<ll> s(n + 1); partial_sum(all(a), s.begin() + 1);
    vector f(n, vector<ll>(n)); vector opt(n, vector<int>(n));
    for (int i = 0; i < n; ++i) opt[i][i] = i;
    for (int len = 2; len <= n; ++len) for (int l = 0; l + len <= n; ++l) {
        int r = l + len - 1; f[l][r] = LINF;
        for (int k = opt[l][r - 1]; k <= min(r - 1, opt[l + 1][r]); ++k) {
            ll v = f[l][k] + f[k + 1][r] + (s[r + 1] - s[l]);
            if (v < f[l][r]) { f[l][r] = v; opt[l][r] = k; }
        }
    }
    return f[0][n - 1];
}
