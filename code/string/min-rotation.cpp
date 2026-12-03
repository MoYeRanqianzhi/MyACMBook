int minRotation(const string& s) {
    int n = sz(s), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        unsigned char a = s[(i + k) % n], b = s[(j + k) % n];
        if (a == b) { k++; continue; }
        // 若从 i 开始的串较大，则从 i 到 i+k 开始的串也各有一个更小的对手。
        if (a > b) i += k + 1;
        else j += k + 1;
        if (i == j) j++;
        k = 0;
    }
    return min(i, j);  // 周期串可能有多个最小起点，取最早的一个
}
