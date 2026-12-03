// 在固定 NTT 质数下求一个平方根。3 是原根，因此也是二次非剩余。
int fieldRoot(int a) {
    if (!a) return 0;
    int p = NTT_MOD, s = countr_zero((unsigned)(p-1)), q = (p-1) >> s;
    if (nttPow(a, (p-1)/2) != 1) return -1;
    ll r = nttPow(a, (q+1)/2), t = nttPow(a,q), c = nttPow(3,q);
    while (t != 1) {
        int i = 0; ll x = t;
        while (x != 1) x = x*x % p, ++i;
        ll b = nttPow(c, 1 << (s-i-1));
        r = r*b % p; c = b*b % p; t = t*c % p; s = i;
    }
    return min((int)r, p-(int)r);
}
optional<Poly> fpsSqrt(const Poly& a, int n) {
    int v = 0;
    while (v < n && (v >= sz(a) || !a[v])) ++v;
    if (v == n) return Poly(n);
    if (v % 2) return nullopt;
    int r = fieldRoot(a[v]);
    if (r < 0) return nullopt;
    Poly f(a.begin()+v, a.begin()+min(n,sz(a))), b{r};
    while (sz(b) < n-v) {
        int k = min(n-v, 2*sz(b));
        auto c = mulLow(cut(f,k), fpsInv(b,k), k); b.resize(k);
        for (int i = 0; i < k; i++)
            b[i] = (ll)(b[i]+c[i]) * ((NTT_MOD+1)/2) % NTT_MOD;
    }
    Poly ans(n); copy(all(b), ans.begin()+v/2); return ans;
}
