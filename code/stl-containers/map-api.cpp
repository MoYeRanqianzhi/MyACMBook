// 用 map 计数，用 multimap 记录同一个键出现过的所有下标。
pair<map<int, int>, multimap<int, int>> indexKeys(const vector<int>& keys) {
    map<int, int> freq;
    multimap<int, int> rows;
    for (int i = 0; i < sz(keys); ++i) {
        ++freq[keys[i]];
        rows.emplace(keys[i], i);
    }
    return {freq, rows};
}
