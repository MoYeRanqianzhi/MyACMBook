long double x; ll n; cin >> x >> n;     // n 是非负整数
ll down = ll(floor(x));                 // 向下取整，要求结果装得进 ll
ll up = ll(ceil(x));                    // 向上取整，不是简单地加 1
ll near = llround(x);                   // 最近整数，半整数向远离 0 的方向取整
ll cut = ll(trunc(x));                  // 去掉小数部分，负数时不同于 floor
ll r = ll(sqrtl(n));                    // 浮点开方只能给整数平方根的初值
while (r + 1 <= n / (r + 1)) ++r;       // 估小了就往上调，不计算平方
while (r && r > n / r) --r;             // 估大了就往下调，r 为 0 时避免除以 0
long double len = hypot(x, 4.0L);       // 点 (x, 4) 到原点的距离
long double angle = atan2(4.0L, x);           // (x, 4) 所在的方向，纵坐标在前
long double deg = angle * 180 / numbers::pi_v<long double>;  // 弧度转角度
long double y = len * sin(angle);             // 从极坐标还原纵坐标
long double p = 0.001L;                       // 单次独立试验的成功概率
long double hit = -expm1(10 * log1p(-p));     // 十次至少成功一次，避免 1 减近似的 1
cout << down << ' ' << up << ' ' << r;  // r 是平方不超过 n 的最大整数
