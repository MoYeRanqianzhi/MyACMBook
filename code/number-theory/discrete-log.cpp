// 要先抄 exgcd。先逐个约去 a 与模数的公因子，剩下的就是普通的 BSGS。
ll discreteLog(ll a, ll b, int m) {
    a = (a % m + m) % m; b = (b % m + m) % m;
    ll k = 1 % m, used = 0;
    for (ll g; (g = gcd(a, (ll)m)) > 1; ++used) {
        if (k == b) return used;  // 约去这个 a 之前，先看已约去的个数是否就是答案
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
        baby.emplace(v, j);  // 幂值重复时只保留最小的 j
    ll jump = invMod(v, m);
    for (int i = 0; i < step; i++, target = target * jump % m)
        if (baby.count(target)) return used + i * step + baby[target];
    return -1;
}
