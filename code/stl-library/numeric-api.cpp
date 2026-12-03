// p[i] 是前 i 项的和，p[r] - p[l] 是 [l, r) 的和。
vector<ll> prefixSums(const vector<int>& a) {
    vector<ll> p(a.size() + 1);
    // partial_sum 用输入元素的类型累加，只把输出改成 ll 不够。
    vector<ll> wide(all(a));
    partial_sum(all(wide), p.begin() + 1);
    return p;
}
