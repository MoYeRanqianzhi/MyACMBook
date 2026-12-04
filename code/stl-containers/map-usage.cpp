map<int, int> mp;                    // 键是输入的数，值是出现次数
multimap<int, int> rows;             // 一个数可以对应多个下标
for (int i = 0, x; cin >> x; ++i) {  // 下标从 0 开始
    mp[x]++;                         // 新键的计数从 0 开始
    rows.emplace(x, i);              // 同一个键的记录按插入顺序排列
}
for (auto& [k, v] : mp)              // 按键的升序访问键和值
    cout << k << ':' << v << ' ';    // k 不可修改，v 可以修改
bool has = mp.contains(9);           // 查 9 是否存在，不会插入键 9
auto [l, r] = rows.equal_range(4);   // 取出所有键为 4 的记录
for (auto it = l; it != r; ++it)     // 没有匹配时循环一次也不进
    cout << it->second << ' ';       // 输出对应的下标
