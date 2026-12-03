// 先抄 exgcd。剥掉公因子后，剩下的是普通 BSGS。
ll discreteLog(ll a, ll b, int m) {
    a = (a % m + m) % m; b = (b % m + m) % m;
    ll k = 1 % m, used = 0;
    for (ll g; (g = gcd(a, (ll)m)) > 1; ++used) {
        if (k == b) return used;  // 约去 a 以前先试指数 0
        if (b % g) return -1;
        b /= g; m /= g;
        k = k * (a / g) % m;
    }
    if (m == 1) return used;
    ll target = b * invMod(k, m) % m, step = 1;
    while (step * step < m) ++step;
    unordered_map<ll, int> baby;
    ll v = 1;
    for (int j = 0; j < step; j++, v = v * a % m)
        baby.emplace(v, j);  // 重复幂只留最小的 j
    ll jump = invMod(v, m);
    for (int i = 0; i < step; i++, target = target * jump % m)
        if (baby.count(target)) return used + i * step + baby[target];
    return -1;
}
