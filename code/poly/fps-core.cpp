// 要先抄 ntt。cut 截取或补零到 n 项；mulLow 相乘后只保留低 n 项。
using Poly = vector<int>;
Poly cut(const Poly& a, int n) {
    Poly b(a.begin(), a.begin() + min(n, sz(a))); b.resize(n); return b;
}
Poly mulLow(Poly a, Poly b, int n) {
    if (sz(a) > n) a.resize(n);
    if (sz(b) > n) b.resize(n);
    auto c = multiply(move(a), move(b)); c.resize(n); return c;
}
Poly fpsInv(const Poly& a, int n) {
    if (!n) return {};
    Poly b{(int)nttPow(a[0], NTT_MOD-2)};
    while (sz(b) < n) {
        int k = min(n, 2*sz(b));
        Poly e = mulLow(cut(a,k), b, k);
        for (int& x : e) if (x) x = NTT_MOD - x;
        e[0] = (e[0] + 2) % NTT_MOD;
        b = mulLow(b, e, k);  // 误差 1-A*B 变成原来的平方，正确的项数翻倍
    }
    return b;
}
Poly fpsLog(const Poly& a, int n) {
    if (!n) return {};
    Poly d(n-1), inv(n), ans(n);
    for (int i = 1; i < min(n,sz(a)); i++) d[i-1] = (ll)i*a[i] % NTT_MOD;
    d = mulLow(d, fpsInv(a,n), n-1);
    if (n > 1) inv[1] = 1;
    for (int i = 2; i < n; i++)
        inv[i] = NTT_MOD - (ll)(NTT_MOD/i)*inv[NTT_MOD%i] % NTT_MOD;
    for (int i = 1; i < n; i++) ans[i] = (ll)d[i-1]*inv[i] % NTT_MOD;
    return ans;
}
Poly fpsExp(const Poly& a, int n) {
    if (!n) return {};
    Poly b{1};
    while (sz(b) < n) {
        int k = min(n, 2*sz(b)); auto e = fpsLog(b,k);
        for (int i = 0; i < k; i++)
            e[i] = ((i < sz(a) ? a[i] : 0) - e[i] + NTT_MOD) % NTT_MOD;
        e[0] = (e[0] + 1) % NTT_MOD;
        b = mulLow(b, e, k);
    }
    return b;
}
