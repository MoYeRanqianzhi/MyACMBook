using u64 = unsigned long long;
u64 mulMod(u64 a, u64 b, u64 m) { return (u64)((__uint128_t)a * b % m); }
u64 powMod(u64 a, u64 e, u64 m) {
    u64 r = 1;
    for (a %= m; e; e >>= 1, a = mulMod(a, a, m))
        if (e & 1) r = mulMod(r, a, m);
    return r;
}
bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (n % p == 0) return n == p;
    u64 d = n - 1;
    int s = 0;
    while (d % 2 == 0) d /= 2, s++;
    for (u64 a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        u64 x = powMod(a, d, n);
        if (x == 0 || x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int i = 1; i < s && composite; i++)
            if ((x = mulMod(x, x, n)) == n - 1) composite = false;
        if (composite) return false;
    }
    return true;
}
// 计算 (v * v + c) mod n。n 接近 2^64 时两个余数直接相加会溢出，所以先和 n - c 比较。
u64 rhoStep(u64 v, u64 c, u64 n) {
    u64 r = mulMod(v, v, n);
    return r >= n - c ? r - (n - c) : r + c;
}
u64 pollard(u64 n) {  // 返回合数 n 的一个非平凡因子
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    if (n % 2 == 0) return 2;
    while (true) {
        u64 x = rng() % n, y = x, c = rng() % (n - 1) + 1, d = 1;
        auto f = [&](u64 v) { return rhoStep(v, c, n); };
        while (d == 1) {
            u64 q = 1, xs = x, ys = y;
            for (int i = 0; i < 64; i++)
                x = f(x), y = f(f(y)), q = mulMod(q, x > y ? x - y : y - x, n);
            d = gcd(q, n);
            if (d == n) {  // 这一批累乘后得到 n，退回去逐个检查
                x = xs, y = ys, d = 1;
                while (d == 1) x = f(x), y = f(f(y)), d = gcd(x > y ? x - y : y - x, n);
            }
        }
        if (d != n) return d;
    }
}
void factorize(u64 n, vector<u64>& out) {
    if (n == 1) return;
    if (isPrime(n)) return out.push_back(n);
    u64 d = pollard(n);
    factorize(d, out), factorize(n / d, out);
}
vector<u64> factorize(u64 n) {
    vector<u64> r;
    factorize(n, r);
    sort(r.begin(), r.end());
    return r;
}
