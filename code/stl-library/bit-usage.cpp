ull mask; cin >> mask;                             // 用无符号类型保存 64 位掩码
int ones = popcount(mask);                         // 1 的个数，参数可以为 0
int width = bit_width(mask);                       // 表示这个数要几位，0 需要 0 位
int low = countr_zero(mask);                       // 最低的 1 的下标；全 0 时返回 64
int highZeros = countl_zero(mask);                 // 最高位起连续的 0 的个数
bool power = has_single_bit(mask);                 // 0 不是 2 的幂
ull floorPower = bit_floor(mask);                  // 不超过 mask 的最大二次幂，0 返回 0
for (ull rest = mask; rest; rest &= rest - 1)      // 每轮清掉最低的 1
    cout << __builtin_ctzll(rest) << ' ';          // rest 非零才能调用内建版本
cout << ones << ' ' << __builtin_popcountll(mask);  // 两种方式数 1
