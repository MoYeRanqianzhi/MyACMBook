vector<ll> v(3);                                  // 输入用 ll，前缀和也按 ll 算
for (ll& x : v) cin >> x;                         // 依次读三个数
ll sum = accumulate(all(v), 0LL);                 // 初值决定累加器类型
vector<int> id(v.size());                         // 给每个位置编号
iota(all(id), 0);                                 // 填入 0、1、2
vector<ll> p(v.size() + 1);                       // p[0] 留作空前缀的和
partial_sum(all(v), p.begin() + 1);               // p[i] 是前 i 项的和
vector<ll> delta(v.size());                       // 存相邻两项之差
adjacent_difference(all(v), delta.begin());       // 第一项仍等于 v[0]
ll dot = inner_product(all(v), id.begin(), 0LL);  // 每项先乘对应编号再加
ll divisor = gcd(v[0], v[1]);                     // 最大公约数是非负数
ll multiple = lcm(v[0], v[1]);                    // 最小公倍数必须能装进 ll
cout << sum << ' ' << p[3] - p[1];                // 总和、下标在 [1, 3) 的和
