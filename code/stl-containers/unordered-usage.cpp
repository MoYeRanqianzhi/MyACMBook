int n; cin >> n;                                  // 已知输入的键数
unordered_set<ll, SafeHash> seen;                 // 先抄整数哈希结构体 SafeHash
unordered_map<ll, int, SafeHash> freq;            // 键是整数，值是计数
seen.reserve(n); freq.reserve(n);                 // 按元素个数而不是字节数预留桶
for (int i = 0; i < n; ++i) {                     // 逐个处理，不必把所有输入存起来
    ll x; cin >> x;                               // 键可能超过 int 的范围
    if (seen.insert(x).second) cout << x << ' ';  // 首次出现时才输出
    ++freq[x];                                    // 不存在的键从 0 开始计数
}
auto it = freq.find(7);                           // 单纯查询不写 freq[7]
if (it != freq.end()) cout << it->second;         // 找得到才能读值
