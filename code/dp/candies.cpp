int candies(const vector<int>& limit, int k) {
    vector<int> f(k + 1), next(k + 1); f[0] = 1;
    for (int a : limit) {
        int sum = 0;
        for (int j = 0; j <= k; ++j) {
            if ((sum += f[j]) >= MOD) sum -= MOD;
            if (j > a && (sum -= f[j - a - 1]) < 0) sum += MOD;
            next[j] = sum;  // 上一行从 max(0,j-a) 到 j 的和
        }
        swap(f, next);
    }
    return f[k];
}
