vector<int> inverseTable(int n, int p) {
    vector<int> inv(n + 1);
    if (n) inv[1] = 1;
    for (int i = 2; i <= n; i++)
        inv[i] = p - (ll)(p / i) * inv[p % i] % p;
    return inv;
}
