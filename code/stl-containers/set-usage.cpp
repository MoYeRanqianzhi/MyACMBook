set<int> s; multiset<int> bag;                   // 同一份输入，分别去重和保留重复
for (int x; cin >> x;) {                         // 把每个键放入两种集合
    s.insert(x); bag.insert(x);                  // 两者的遍历顺序都是升序
}
for (int x : s) cout << x << ' ';                // 每个不同的键只输出一次
if (!s.empty()) cout << *prev(s.end()) << '\n';  // 最大值在末尾的前一个位置
int key = 5;                                     // 查找 5 的邻居
auto it = s.lower_bound(key);                    // 第一个大于等于 5 的位置
if (it != s.begin()) cout << *prev(it) << ' ';   // 严格小于 5 的最大值
if (it != s.end()) cout << *it << ' ';           // 大于等于 5 的最小值
auto hi = s.upper_bound(key);                    // 若要严格大于 5，就查上界
if (hi != s.end()) cout << *hi << '\n';          // 上界也可能是 end()
if (auto p = bag.find(key); p != bag.end())      // 先确认找到了
    bag.erase(p);                                // 只删这一份；erase(key) 会删光
