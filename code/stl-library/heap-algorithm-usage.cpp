vector<int> a(5);                               // 一组带正负号的分数
for (int& x : a) cin >> x;                      // 读入五项
auto neg = [](int x) { return x < 0; };         // 判断负数
auto cut = partition(all(a), neg) - a.begin();  // 负数移到前面，记下分界下标
bool split = is_partitioned(all(a), neg);       // 检查分界两侧
stable_sort(all(a));                            // 升序，相等元素的相对次序不变
bool sorted = is_sorted(all(a));                // 此时检查结果为真
make_heap(all(a));                              // 在同一数组上建大根堆
a.push_back(9); push_heap(all(a));              // 先追加，再把它移到堆中合适的位置
pop_heap(all(a));                               // 堆顶到了末尾，数组还没缩短
int top = a.back(); a.pop_back();               // 取走这一项后剩下的区间仍是堆
sort_heap(all(a));                              // 把剩余堆排成升序，之后不再是堆
cout << cut << ' ' << top;                      // 输出负数个数和取出的最大值
