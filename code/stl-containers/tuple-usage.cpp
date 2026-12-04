vector<pii> points(3);                                 // 三个点，每个点有两个整数坐标
for (auto& [x, y] : points) cin >> x >> y;             // 引用绑定才能读进原数组
sort(all(points));                                     // 先按第一项升序，再按第二项升序
auto [x, y] = points.front();                          // 复制字典序最小的点
int u, v; tie(u, v) = points.back();                   // 已有变量用 tie 拆包
bool before = tie(y, x) < tie(v, u);                   // 换成先比较纵坐标
int id = 0;                                            // 给最小的点加上编号
auto record = make_tuple(x, y, id);                    // 保存三个字段
get<2>(record) = 7;                                    // 按编译时下标修改第三项
for (auto [a, b] : points) cout << a << ',' << b << ' ';  // 只读遍历
