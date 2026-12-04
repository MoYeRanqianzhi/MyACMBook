vector<int> v(5);                              // 查找和计数不要求有序
for (int& x : v) cin >> x;                     // 读入序列
auto pos = [](int x) { return x > 0; };        // 条件可换成题目要求
auto hit = find(all(v), 2);                    // 找第一个 2
auto first = find_if(all(v), pos);             // 找第一个正数
auto cnt = count(all(v), 2);                   // 数一数有几个 2
auto positives = count_if(all(v), pos);        // 数正数
bool every = all_of(all(v), pos);              // 空区间也算全部满足
bool some = any_of(all(v), pos);               // 空区间不算至少有一个
bool none = none_of(all(v), pos);              // 是否没有正数
auto same = adjacent_find(all(v));             // 相邻相等时返回前一项的位置
vector<int> pat = {2, 2};                      // 待匹配的连续片段
auto start = search(all(v), all(pat));         // 找不到时等于 v.end()
auto [lo, hi] = minmax_element(all(v));        // 第一个最小值和最后一个最大值
bool match = equal(all(v), all(pat));          // 两段长度不同就不相等
bool earlier = lexicographical_compare(all(v), all(pat));  // 比较字典序
if (lo != v.end()) cout << *lo << ' ' << *hi;  // 空区间不可取值
