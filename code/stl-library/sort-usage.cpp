vector<int> score(4);                          // 下标是编号，值是分数
for (int& x : score) cin >> x;                 // 各读一个分数
vector<int> id = {0, 1, 2, 3};                 // 要排序的是编号，不搬动分数
auto better = [&](int a, int b) {              // [&] 让函数能按引用读取外面的 score
    if (score[a] != score[b]) return score[a] > score[b];  // 先比分数
    return a < b;                              // 同分时编号小的排前，相同编号返回 false
};
sort(all(id), better);                         // 把比较函数作为第三个参数
for (int i : id) cout << i << ' ';             // 按名次输出编号
auto best = score;                             // 在副本上选最大的两项
partial_sort(best.begin(), best.begin() + 2, best.end(), greater<int>());  // 前两项降序
auto values = score;                        // 保留编号和分数的对应关系
auto mid = values.begin() + sz(values) / 2;      // 偶数项时取靠右的中位数
nth_element(values.begin(), mid, values.end());  // 此时只有 *mid 的名次确定
cout << '\n' << best[0] << ' ' << best[1] << ' ' << *mid;  // 输出所选分数
