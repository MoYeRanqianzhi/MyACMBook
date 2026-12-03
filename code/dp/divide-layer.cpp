// prev[k] 是上一层的结果。对 j = first..n，以非空的 [k,j) 为最后一段求 f[j]。
template <class Cost>
vector<ll> divideLayer(const vector<ll>& prev, int first, Cost cost) {
    int n = sz(prev) - 1;
    vector<ll> f(n + 1, LINF);
    auto fillRange = [&](auto& self, int l, int r, int a, int b) -> void {
        if (l > r) return;
        int j = midpoint(l, r), opt = a;
        for (int k = a; k <= min(b, j - 1); ++k) if (prev[k] != LINF) {
            ll v = prev[k] + cost(k, j);
            if (v < f[j]) { f[j] = v; opt = k; }  // 有多个最优切点时取最左的
        }
        self(self, l, j - 1, a, opt);
        self(self, j + 1, r, opt, b);
    };
    fillRange(fillRange, first, n, first - 1, n - 1);
    return f;
}
