// 返回最小的 k 个数，升序排列。k 可以是 0 或数组长度。
vector<int> smallest(vector<int> a, int k) {
    if (k < sz(a)) nth_element(a.begin(), a.begin() + k, a.end());
    a.resize(k);  // 分界线左边是要的数，但内部还没有排好。
    sort(all(a));
    return a;
}
