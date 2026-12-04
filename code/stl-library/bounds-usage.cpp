vector<int> v(5); int x;                      // 在有重复值的数组里查 x
for (int& t : v) cin >> t;                    // 输入不要求已有序
cin >> x; sort(all(v));                       // 二分前按同一种顺序排好
auto i = lower_bound(all(v), x) - v.begin();  // 首个不小于 x 的下标
if (i != sz(v)) cout << v[i] << ' ';          // 等于长度时不能访问
if (i != 0) cout << v[i - 1] << ' ';          // 严格小于 x 的最大值
auto j = upper_bound(all(v), x) - v.begin();  // 首个大于 x 的下标
auto [l, r] = equal_range(all(v), x);         // 所有 x 占据的区间
bool exists = binary_search(all(v), x);       // 只判断是否存在
cout << j - i << ' ' << r - l;                // 两种方法求 x 的出现次数
