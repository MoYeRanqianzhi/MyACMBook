// 先抄 trialFactor 和 qpow。
ll eulerPhi(int m) {
    ll v = m;
    for (auto [p, e] : trialFactor(m)) v = v / p * (p - 1);
    return v;
}
ll order(ll a, int m) {  // 要求 a 与 m 互质，否则 a 的正次幂不会等于 1
    ll k = eulerPhi(m);
    for (auto [p, e] : trialFactor(k))
        while (k % p == 0 && qpow(a, k / p, m) == 1) k /= p;
    return k;
}
int primitiveRoot(int m) {
    ll k = eulerPhi(m);
    auto f = trialFactor(k);
    for (int g = 1; g < m; g++) {
        if (gcd(g, m) != 1) continue;
        bool ok = true;
        for (auto [p, e] : f) if (qpow(g, k / p, m) == 1) { ok = false; break; }
        if (ok) return g;
    }
    return -1;
}
