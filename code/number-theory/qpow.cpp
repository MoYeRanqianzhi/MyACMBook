ll qpow(ll a, ll b, ll mod = MOD) {
    ll r = 1;
    for (a %= mod; b; b >>= 1, a = a * a % mod)
        if (b & 1) r = r * a % mod;
    return r;
}
vector<ll> fac, ifac;
void initComb(int n) {
    fac.assign(n + 1, 1), ifac.assign(n + 1, 1);
    for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % MOD;
    ifac[n] = qpow(fac[n], MOD - 2);
    for (int i = n; i > 0; i--) ifac[i - 1] = ifac[i] * i % MOD;
}
ll C(int n, int m) {
    return m < 0 || m > n ? 0 : fac[n] * ifac[m] % MOD * ifac[n - m] % MOD;
}
