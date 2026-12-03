// 要先抄 mint。交换两行时行列式变号；消成上三角后，行列式是主对角线上各项的乘积。
Mint det(vector<vector<Mint>> a) {
    Mint ans = 1;
    for (int j = 0; j < sz(a); j++) {
        int t = j;
        while (t < sz(a) && a[t][j] == 0) ++t;
        if (t == sz(a)) return 0;
        if (t != j) { swap(a[t], a[j]); ans = -ans; }
        ans *= a[j][j]; Mint inv = a[j][j].inv();
        for (int i = j + 1; i < sz(a); i++) {
            Mint k = a[i][j] * inv;
            for (int c = j; c < sz(a); c++) a[i][c] -= k * a[j][c];
        }
    }
    return ans;
}
Mint treeCount(int n, const vector<pii>& edges) {
    vector<vector<Mint>> a(n - 1, vector<Mint>(n - 1));
    for (auto [u,v] : edges) if (u != v) {
        if (u < n-1) a[u][u] += 1;
        if (v < n-1) a[v][v] += 1;
        if (u < n-1 && v < n-1) { a[u][v] -= 1; a[v][u] -= 1; }
    }
    return det(a);
}
