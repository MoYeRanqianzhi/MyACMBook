// 从下标 i 起删掉至多 k 项，返回下一项；删到末尾就没有下一项。
optional<int> cut(vector<int>& v, int i, int k) {
    auto it = v.begin() + i;
    auto after = v.erase(it, it + min(k, sz(v) - i));
    if (after == v.end()) return nullopt;
    return *after;
}
