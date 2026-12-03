// 要先抄 ntt。把每个系数按底数拆成若干位，两位之间的卷积结果小于 NTT 模数，能精确得到。
vector<int> anyProduct(vector<int> a, vector<int> b, int m) {
    if (a.empty() || b.empty()) return {};
    int len = min(sz(a), sz(b)), base = 2;
    while (1LL * len * (2*base-1) * (2*base-1) < NTT_MOD) base *= 2;
    vector<int> ans(sz(a) + sz(b) - 1);
    auto split = [&](vector<int>& v) {
        vector<vector<int>> parts;
        for (int& x : v) { x %= m; if (x < 0) x += m; }
        while (*max_element(all(v))) {
            vector<int> digit;
            for (int& x : v) { digit.push_back(x % base); x /= base; }
            parts.push_back(move(digit));
        }
        return parts;
    };
    auto u = split(a), v = split(b);
    for (int i = 0, wi = 1; i < sz(u); i++, wi = (ll)wi * base % m) {
        int w = wi;
        for (auto& y : v) {
            auto c = multiply(u[i], y);
            for (int j = 0; j < sz(ans); j++) ans[j] = (ans[j] + (ll)w*c[j]) % m;
            w = (ll)w * base % m;
        }
    }
    return ans;
}
