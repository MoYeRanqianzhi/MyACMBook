// 非负整数 n 的平方根向下取整。先用浮点 sqrt 估一个近似值，再用整数运算修正误差。
ll floorRoot(ll n) {
    ll r = ll(sqrt((long double)n));
    while (r + 1 <= n / (r + 1)) ++r;
    while (r && r > n / r) --r;  // 不算 r*r，避免在上界附近溢出。
    return r;
}
