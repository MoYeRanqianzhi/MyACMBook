// 返回每一项的名次，最小值的名次为 0；相同的数取同一名次。
vector<int> ranks(const vector<int>& a) {
    auto v = a;
    sort(all(v));
    v.erase(unique(all(v)), v.end());
    vector<int> ans;
    for (int x : a) ans.push_back(lower_bound(all(v), x) - v.begin());
    return ans;
}
// 已排序的 v 中，[lo, hi] 内共有几项？不算 hi + 1，避免溢出。
int rangeCount(const vector<int>& v, int lo, int hi) {
    if (lo > hi) return 0;
    return upper_bound(all(v), hi) - lower_bound(all(v), lo);
}
// 升序是第一种排列，先处理再求下一种。空序列也有一种排列。
void permutations(vector<int> a, auto visit) {
    sort(all(a));
    do { visit(a); } while (next_permutation(all(a)));
}
