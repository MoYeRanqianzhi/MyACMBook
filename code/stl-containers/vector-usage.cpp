int n, m;
cin >> n >> m;
vector<int> a(n);                           // n 个 0
for (auto& x : a) cin >> x;                 // 读入 n 个数；要写 &，否则读进的是副本
vector<int> b(n, -1);                       // n 个 -1
vector<int> c = {3, 1, 2};                  // 直接列出元素
vector<int> d(a.begin(), a.begin() + 2);    // 复制 a 的前两个元素
vector<vector<int>> g(n, vector<int>(m));   // n 行 m 列，全是 0；用 g[i][j] 访问
vector<vector<int>> adj(n);                 // 邻接表：n 个空数组
adj[0].push_back(1);                        // 加一条从 0 到 1 的边

for (int x : a) cout << x << ' ';           // 只读遍历
for (int i = 0; i < sz(a); i++) a[i] *= 2;  // 按下标修改
for (int v : adj[0]) cout << v << '\n';     // 遍历 0 的邻居

sort(all(a));                               // 升序；降序写 sort(all(a), greater<int>())
a.erase(unique(all(a)), a.end());           // 排序后去重
int mx = *max_element(all(a));              // 最大值；a 不能为空
ll sum = accumulate(all(a), 0LL);           // 求和；初值写 0LL 才按 long long 累加
