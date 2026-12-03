// 下标 0 到 9 分别存各个数字出现的次数。
array<int, 10> digitCounts(const string& s) {
    array<int, 10> cnt{};
    for (char c : s) ++cnt[c - '0'];
    return cnt;
}
