struct DoubleHash {
    static constexpr array<int, 2> mod{1000000007, 1000000009};
    static array<int, 2> bases() {
        // 所有对象共用同一对底数，否则不能比较不同串的子串。
        static const auto b = [] {
            mt19937_64 gen(chrono::steady_clock::now().time_since_epoch().count());
            array<int, 2> a;
            for (int k = 0; k < 2; k++)
                a[k] = uniform_int_distribution<int>(256, mod[k] - 2)(gen);
            return a;
        }();
        return b;
    }
    vector<array<int, 2>> h, p;
    DoubleHash(const string& s) : h(s.size() + 1), p(s.size() + 1) {
        auto b = bases();
        p[0] = {1, 1};
        for (int i = 0; i < sz(s); i++) for (int k = 0; k < 2; k++) {
            h[i + 1][k] = (1LL * h[i][k] * b[k] + (unsigned char)s[i]) % mod[k];
            p[i + 1][k] = 1LL * p[i][k] * b[k] % mod[k];
        }
    }
    array<int, 2> get(int l, int r) const {
        array<int, 2> v;
        for (int k = 0; k < 2; k++) {
            ll cut = 1LL * h[l][k] * p[r - l][k] % mod[k];
            v[k] = (h[r][k] - cut + mod[k]) % mod[k];
        }
        return v;
    }
};
