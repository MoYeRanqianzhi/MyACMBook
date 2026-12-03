// 要先抄 mint。递推式为 s[i] = c[0]*s[i-1] + c[1]*s[i-2] + ...，即 c[j-1] 乘 s[i-j]。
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
        // 对特征多项式取余：从高次到低次，把 x^k 及更高次的项换成低次项。
        for (int i = 2*k-2; i >= k; i--)
            for (int j = 1; j <= k; j++) t[i-j] += t[i]*c[j-1];
        t.resize(k); return t;
    };
    vector<Mint> a(k), x(k); a[0] = 1;
    if (k == 1) x[0] = c[0]; else x[1] = 1;
    for (; n; n >>= 1, x = combine(x,x)) if (n&1) a = combine(a,x);
    return inner_product(all(a),s.begin(),Mint(0));
}
