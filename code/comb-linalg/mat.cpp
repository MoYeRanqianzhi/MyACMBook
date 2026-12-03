struct Mat {
    int n;
    vector<vector<ll>> a;
    Mat(int n, bool identity = false) : n(n), a(n, vector<ll>(n)) {
        if (identity)
            for (int i = 0; i < n; i++) a[i][i] = 1;
    }
    Mat operator*(const Mat& o) const {
        Mat r(n);
        for (int i = 0; i < n; i++)
            for (int k = 0; k < n; k++)
                if (a[i][k])
                    for (int j = 0; j < n; j++)
                        r.a[i][j] = (r.a[i][j] + a[i][k] * o.a[k][j]) % MOD;
        return r;
    }
};
Mat mpow(Mat b, ll k) {
    Mat r(b.n, true);
    for (; k; k >>= 1, b = b * b)
        if (k & 1) r = r * b;
    return r;
}
