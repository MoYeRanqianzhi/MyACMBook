// 把最后 k 个数按倒序取出；k 比长度大时取全部。
vector<int> lastFirst(const vector<int>& v, int k) {
    auto r = v.rbegin();
    return {r, next(r, min(k, sz(v)))};
}
