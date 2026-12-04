array<int, 3> a{};                   // 三个整数初值都是 0
for (int& x : a) cin >> x;           // 长度固定，直接逐项读入
auto original = a;                   // 复制整组数据
sort(all(a));                        // 按升序排好
ll span = ll(a.back()) - a.front();  // 用两端求极差
array<int, 3> b = {1, 2, 3};         // 按顺序给三个位置赋初值
b.fill(-1);                          // 所有位置都改为 -1
b[0] = a.front();                    // 只改下标 0
a.swap(b);                           // 两组元素逐个交换
for (int x : b) cout << x << ' ';    // b 现在保存着排好序的数
