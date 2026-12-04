vector<int> v(4);                                 // 先分出四个位置
for (auto& x : v) cin >> x;                       // 按输入顺序填入
for (auto it = v.begin(); it != v.end(); ++it)    // 走到 end() 就停，它不是元素
    cout << *it << ' ';                           // 用 * 读取当前位置的值
auto mid = next(v.begin(), 2);                    // 指向下标 2，不改变起点
*mid = v.front();                                 // 通过迭代器修改元素
auto tail = prev(v.end());                        // 非空才能退到最后一个元素
auto gap = distance(mid, tail);                   // 从 mid 到 tail 的步数
advance(mid, -1);                                 // 把 mid 本身往回移一步
for (auto it = v.rbegin(); it != v.rend(); ++it)  // 反向迭代器也用 ++
    cout << *it << ' ';                           // 从尾到头输出
