ll exgcd(ll a, ll b, ll& x, ll& y) {  // 返回 gcd(a, b)，同时求出 ax + by = gcd 的一组解
    if (!b) return x = 1, y = 0, a;
    ll d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
ll invMod(ll a, ll m) {  // a 在模 m 下的逆元，不存在返回 -1
    ll x, y;
    a %= m;
    if (a < 0) a += m;
    if (exgcd(a, m, x, y) != 1) return -1;
    return x < 0 ? x + m : x % m;
}
// 合并方程组 x ≡ r[i] (mod m[i])，返回 {最小非负解, lcm}；
// 无解返回 {-1, -1}。要求 lcm 不超过 long long
pair<ll, ll> crt(const vector<ll>& r, const vector<ll>& m) {
    ll R = 0, M = 1;
    for (size_t i = 0; i < r.size(); i++) {
        ll x, y, g = exgcd(M, m[i], x, y);
        ll d = (ll)(((__int128)r[i] - R) % m[i]);
        if (d < 0) d += m[i];
        if (d % g) return {-1, -1};
        ll t = m[i] / g;
        ll k = (ll)((__int128)(d / g) * x % t);
        if (k < 0) k += t;
        R = (ll)((R + (__int128)M * k) % (M * t));
        M *= t;
    }
    return {R, M};
}
