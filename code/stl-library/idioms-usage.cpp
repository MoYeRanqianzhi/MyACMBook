vector<int> a(4);                                      // 原数组要保留输入顺序
for (int& x : a) cin >> x;                             // 输入可以有重复
auto keys = a; sort(all(keys));                        // 在副本上整理键
keys.erase(unique(all(keys)), keys.end());             // 每个不同的键只留一份
vector<int> rank;                                      // rank[i] 是 a[i] 的编号
for (int x : a) {                                      // 相同的值会得到同一个编号
    int i = lower_bound(all(keys), x) - keys.begin();  // 找到原值的位置
    rank.push_back(i);                                 // keys[i] 可以反查原值
}
for (int i : rank) cout << i << ' ';                   // 按原顺序输出编号
