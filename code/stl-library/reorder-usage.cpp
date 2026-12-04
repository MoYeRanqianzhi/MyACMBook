vector<int> v(4);                                   // 读入可能重复的数
for (int& x : v) cin >> x;                          // 逐项填写
sort(all(v));                                       // 让相同的元素相邻
v.erase(unique(all(v)), v.end());                   // unique 返回新终点，erase 删掉后面
v.erase(remove(all(v), 0), v.end());                // 去掉所有 0，保留其他项的顺序
if (!v.empty()) rotate(v.begin(), v.begin() + 1, v.end());  // 循环左移一位
reverse(all(v));                                    // 原地倒序
for (int x : v) cout << x << ' ';                   // 查看当前顺序
sort(all(v));                                       // 枚举必须从字典序最小的排列开始
int ways = 0;                                       // 记录不同排列的个数
do { ++ways; } while (next_permutation(all(v)));    // 最后一种之后恢复升序
bool hasPrev = prev_permutation(all(v));            // 第一种没有上一个，恢复最后一种
cout << ways;                                       // 空序列也有一个排列
