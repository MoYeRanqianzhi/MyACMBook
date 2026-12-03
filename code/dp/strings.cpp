int lcs(const string& a, const string& b) {
    vector<int> f(b.size() + 1);
    for (char x : a) {
        int diag = 0;
        for (int j = 1; j <= sz(b); ++j) {
            int up = f[j];
            f[j] = x == b[j - 1] ? diag + 1 : max(up, f[j - 1]);
            diag = up;  // 下一列所需的左上角是本列覆盖前的值
        }
    }
    return f.back();
}
int editDistance(const string& a, const string& b) {
    vector<int> f(b.size() + 1); iota(all(f), 0);
    for (int i = 1; i <= sz(a); ++i) {
        int diag = f[0]; f[0] = i;
        for (int j = 1; j <= sz(b); ++j) {
            int up = f[j];
            f[j] = min({up + 1, f[j - 1] + 1, diag + (a[i - 1] != b[j - 1])});
            diag = up;
        }
    }
    return f.back();
}
