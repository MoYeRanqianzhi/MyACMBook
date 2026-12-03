// 从下标 i 开始删除最多 k 个元素，返回被删部分后面的那个元素；删到末尾时返回 nullopt。
optional<int> cut(vector<int>& v, int i, int k) {
    auto it = v.begin() + i;
    auto after = v.erase(it, it + min(k, sz(v) - i));
    if (after == v.end()) return nullopt;
    return *after;
}
