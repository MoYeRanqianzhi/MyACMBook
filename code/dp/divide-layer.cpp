// prev[k] 已知。把 [k,j) 作为非空的最后一段，计算 j=first..n。
template <class Cost>
vector<ll> divideLayer(const vector<ll>& prev, int first, Cost cost) {
    int n = sz(prev) - 1;
    vector<ll> f(n + 1, LINF);
    auto fillRange = [&](auto& self, int l, int r, int a, int b) -> void {
        if (l > r) return;
        int j = midpoint(l, r), opt = a;
        for (int k = a; k <= min(b, j - 1); ++k) if (prev[k] != LINF) {
            ll v = prev[k] + cost(k, j);
            if (v < f[j]) { f[j] = v; opt = k; }  // 并列时取最左
        }
        self(self, l, j - 1, a, opt);
        self(self, j + 1, r, opt, b);
    };
    fillRange(fillRange, first, n, first - 1, n - 1);
    return f;
}
