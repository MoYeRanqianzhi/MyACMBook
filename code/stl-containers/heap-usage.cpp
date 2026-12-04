int n, m; cin >> n >> m;                            // 顶点从 0 编号，边权非负
vector<vector<pii>> g(n);                           // 邻接表里的二元组是（终点，边权）
for (int i = 0, u, v, w; i < m; ++i) {              // 读入有向边
    cin >> u >> v >> w; g[u].emplace_back(v, w);    // 把边接到起点的表里
}
using State = pair<ll, int>;                        // 堆里的二元组是（距离，顶点）
priority_queue<State, vector<State>, greater<State>> pq;  // 距离小的先出
vector<ll> dist(n, LINF);                           // 不可达时保持 LINF，最短路须小于它
dist[0] = 0; pq.push({0, 0});                       // 从顶点 0 出发，要求 n 大于 0
while (!pq.empty()) {                               // 堆里可能有同一顶点的不同距离
    auto [d, u] = pq.top(); pq.pop();               // 先复制，再弹出
    if (d != dist[u]) continue;                     // 不再是当前最短距离就跳过
    for (auto [v, w] : g[u]) {                      // 尝试从 u 走到 v
        if (d + w >= dist[v]) continue;             // 距离没有变短就不入堆
        dist[v] = d + w; pq.push({dist[v], v});     // 新距离和顶点一起入堆
    }
}
for (ll d : dist) cout << (d == LINF ? -1 : d) << ' ';  // 不可达输出 -1
