// T 取 double 或 mint 中的 Mint。返回 {秩, 一组解}；方程组矛盾时返回 {-1, {}}。
template<class T>
pair<int, vector<T>> gauss(vector<vector<T>> a, int m, double eps = 1e-9) {
    int n = sz(a), r = 0; vector<int> col; vector<T> x(m);
    auto zero = [&](T v) {
        if constexpr (is_same_v<T, double>) return abs(v) <= eps;
        else return v == T(0);
    };
    for (int j = 0; j < m && r < n; j++) {
        int t = r;
        for (int i = r + 1; i < n; i++) {
            if constexpr (is_same_v<T, double>) {
                if (abs(a[i][j]) > abs(a[t][j])) t = i;
            } else if (zero(a[t][j])) t = i;
        }
        if (zero(a[t][j])) continue;
        swap(a[r], a[t]); T inv = T(1) / a[r][j];
        for (int k = j; k <= m; k++) a[r][k] *= inv;
        for (int i = 0; i < n; i++) if (i != r) {
            T v = a[i][j];
            for (int k = j; k <= m; k++) a[i][k] -= v * a[r][k];
        }
        col.push_back(j); ++r;
    }
    for (int i = r; i < n; i++) if (!zero(a[i][m])) return {-1, {}};
    for (int i = 0; i < r; i++) x[col[i]] = a[i][m];  // 自由变量取 0
    return {r, x};
}
