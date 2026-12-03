// 返回每一项的名次，最小值的名次为 0；相同的数取同一名次。
vector<int> ranks(const vector<int>& a) {
    auto v = a;
    sort(all(v));
    v.erase(unique(all(v)), v.end());
    vector<int> ans;
    for (int x : a) ans.push_back(lower_bound(all(v), x) - v.begin());
    return ans;
}
// 有序数组 v 中落在 [lo, hi] 内的个数。用 upper_bound 查 hi，不去查 hi + 1，免得溢出。
int rangeCount(const vector<int>& v, int lo, int hi) {
    if (lo > hi) return 0;
    return upper_bound(all(v), hi) - lower_bound(all(v), lo);
}
// 按字典序从小到大枚举 a 的所有不同排列，每种调用一次 visit。先排序才能从第一种开始。
void permutations(vector<int> a, auto visit) {
    sort(all(a));
    do { visit(a); } while (next_permutation(all(a)));
}
