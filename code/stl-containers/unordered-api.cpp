// 记录每个数第一次出现的下标。SafeHash 来自上面的 chash 模板，要一起抄。
unordered_map<ll, int, SafeHash> firstSeen(const vector<ll>& a) {
    unordered_set<ll, SafeHash> seen;
    unordered_map<ll, int, SafeHash> pos;
    for (int i = 0; i < sz(a); ++i)
        if (seen.insert(a[i]).second) pos.emplace(a[i], i);
    return pos;
}
