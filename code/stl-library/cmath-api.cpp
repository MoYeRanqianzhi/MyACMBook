// 非负整数 n 的平方根向下取整。只用浮点数给出起点，再按整数校正。
ll floorRoot(ll n) {
    ll r = ll(sqrt((long double)n));
    while (r + 1 <= n / (r + 1)) ++r;
    while (r && r > n / r) --r;  // 不算 r*r，避免在上界附近溢出。
    return r;
}
