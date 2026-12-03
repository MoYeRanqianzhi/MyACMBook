// 先抄 mint。c[j-1] 乘前 j 项，不含当前项。
vector<Mint> bm(const vector<Mint>& s) {
    vector<Mint> c{1}, last{1}; int k = 0, gap = 1; Mint old = 1;
    for (int i = 0; i < sz(s); i++) {
        Mint d = s[i];
        for (int j = 1; j <= k; j++) d += c[j]*s[i-j];
        if (d == 0) { ++gap; continue; }
        auto save = c; Mint scale = d / old;
        c.resize(max(sz(c), sz(last)+gap));
        for (int j = 0; j < sz(last); j++) c[j+gap] -= scale*last[j];
        if (2*k <= i) { k = i+1-k; last = move(save); old = d; gap = 1; }
        else ++gap;
    }
    c.resize(k+1); c.erase(c.begin());
    for (auto& x : c) x = -x;
    return c;
}
Mint linearTerm(const vector<Mint>& s, const vector<Mint>& c, ll n) {
    if (n < sz(s)) return s[n];
    int k = sz(c); if (!k) return 0;
    auto combine = [&](const vector<Mint>& a, const vector<Mint>& b) {
        vector<Mint> t(2*k-1);
        for (int i = 0; i < k; i++) for (int j = 0; j < k; j++) t[i+j] += a[i]*b[j];
        // x^k 等于 c[0]*x^(k-1) + ... + c[k-1]，从高次往下消。
        for (int i = 2*k-2; i >= k; i--)
            for (int j = 1; j <= k; j++) t[i-j] += t[i]*c[j-1];
        t.resize(k); return t;
    };
    vector<Mint> a(k), x(k); a[0] = 1;
    if (k == 1) x[0] = c[0]; else x[1] = 1;
    for (; n; n >>= 1, x = combine(x,x)) if (n&1) a = combine(a,x);
    return inner_product(all(a),s.begin(),Mint(0));
}
