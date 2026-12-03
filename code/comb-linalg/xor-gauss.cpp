// 每行有 m 个系数，第 m 位是右端；W 至少为 m+1。
template<size_t W>
pair<int, bitset<W>> xorGauss(vector<bitset<W>> a, int m) {
    int r = 0; vector<int> col; bitset<W> x;
    for (int j = 0; j < m && r < sz(a); j++) {
        int t = r;
        while (t < sz(a) && !a[t][j]) ++t;
        if (t == sz(a)) continue;
        swap(a[t], a[r]);
        for (int i = 0; i < sz(a); i++) if (i != r && a[i][j]) a[i] ^= a[r];
        col.push_back(j); ++r;
    }
    for (int i = r; i < sz(a); i++) if (a[i][m]) return {-1, {}};
    for (int i = 0; i < r; i++) x[col[i]] = a[i][m];
    return {r, x};
}
