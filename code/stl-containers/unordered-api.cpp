// 保留每个键第一次出现的位置。先抄 SafeHash。
unordered_map<ll, int, SafeHash> firstSeen(const vector<ll>& a) {
    unordered_set<ll, SafeHash> seen;
    unordered_map<ll, int, SafeHash> pos;
    for (int i = 0; i < sz(a); ++i)
        if (seen.insert(a[i]).second) pos.emplace(a[i], i);
    return pos;
}
