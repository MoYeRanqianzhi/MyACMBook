ordered_set<pii> s;                               // 先抄本节类型，第二项用唯一编号
Counts cnt; MeldHeap a, b;                        // 哈希计数表和两个可合并的大根堆
for (int i = 0, x; cin >> x; ++i) {               // 编号从 0 开始
    s.insert({x, i}); ++cnt[x];                   // 既保留每一份，又能按值查次数
    (i % 2 ? b : a).push(x);                      // 按下标奇偶分到两个堆里
}
auto less5 = s.order_of_key({5, -1});             // 编号都非负，所以只数严格小于 5 的项
auto second = s.find_by_order(1);                 // 下标 1 表示第二小，可能是 end()
if (second != s.end()) cout << second->first << ' ';  // 判界后取值
a.join(b);                                        // 把 b 合并进 a，b 变空
if (!a.empty()) cout << a.top();                  // 读最大值前先判空
