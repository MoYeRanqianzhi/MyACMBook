// 每个键一份计数；另用可重字典保留同一键的所有记录。
pair<map<int, int>, multimap<int, int>> indexKeys(const vector<int>& keys) {
    map<int, int> freq;
    multimap<int, int> rows;
    for (int i = 0; i < sz(keys); ++i) {
        ++freq[keys[i]];
        rows.emplace(keys[i], i);
    }
    return {freq, rows};
}
