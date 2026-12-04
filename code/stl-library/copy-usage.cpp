vector<int> a = {1, 2, 2, 4}, b = {2, 3};                // 两个已升序的区间
vector<int> merged, both, either, only;                  // 输出与输入不重叠
merge(all(a), all(b), back_inserter(merged));            // 合并保留两边的所有项
set_intersection(all(a), all(b), back_inserter(both));   // 每个值取两边份数的较小者
set_union(all(a), all(b), back_inserter(either));        // 每个值取两边份数的较大者
set_difference(all(a), all(b), back_inserter(only));     // 每个值保留 a 多出的份数
vector<int> dst(a.size() + 1);                           // 先创建可写位置，不是 reserve
copy(all(a), dst.begin());                               // 把 a 放到 dst 开头
copy_backward(dst.begin(), dst.end() - 1, dst.end());    // 重叠右移要倒着复制
fill_n(dst.begin(), 1, 0);                               // 空出的第一格填 0
replace(all(dst), 2, 5);                                 // 所有 2 替换成 5
transform(all(dst), dst.begin(), [](int x) { return x * 2; });  // 原地翻倍
vector<int> picked;                                      // 只保留符合条件的值
copy_if(all(dst), back_inserter(picked), [](int x) { return x >= 10; });  // 依序追加
int peak = *max_element(all(dst));                       // dst 至少有一个元素
int capped = clamp(peak, 0, 8);                          // 超过上界时取上界
for (int x : dst) cout << x << ' ';                      // 输出结果
