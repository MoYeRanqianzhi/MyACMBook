vector<ll> prefix(const vector<ll>& a) {
    vector<ll> s(sz(a) + 1);
    for (int i = 0; i < sz(a); ++i) s[i + 1] = s[i] + a[i];
    return s;
}

using Grid = vector<vector<ll>>;
Grid prefix2(const Grid& a) {
    int n = sz(a), m = n ? sz(a[0]) : 0;
    Grid s(n + 1, vector<ll>(m + 1));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            s[i + 1][j + 1] = s[i + 1][j] + (s[i][j + 1] - s[i][j]) + a[i][j];
    return s;
}
ll rect(const Grid& s, int x, int y, int u, int v) {
    // 先分别求这几列在前 u 行和前 x 行的和，再把两者相减
    return (s[u][v] - s[u][y]) - (s[x][v] - s[x][y]);
}
void addRect(Grid& d, int x, int y, int u, int v, ll k) {
    d[x][y] += k; d[u][y] -= k;
    d[x][v] -= k; d[u][v] += k;
}
