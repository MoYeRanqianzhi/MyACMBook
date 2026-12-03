struct StrHash {
    static constexpr uint64_t M = (1ULL << 61) - 1;
    static uint64_t mul(uint64_t a, uint64_t b) {
        __uint128_t c = (__uint128_t)a * b;
        uint64_t r = (uint64_t)(c & M) + (uint64_t)(c >> 61);
        return r >= M ? r - M : r;
    }
    static uint64_t base() {
        static uint64_t b =
            mt19937_64(chrono::steady_clock::now().time_since_epoch().count())()
            % (M - 1000) + 500;
        return b;
    }
    vector<uint64_t> h, p;
    StrHash(const string& s) : h(s.size() + 1), p(s.size() + 1, 1) {
        for (size_t i = 0; i < s.size(); i++) {
            h[i + 1] = mul(h[i], base()) + (unsigned char)s[i];
            if (h[i + 1] >= M) h[i + 1] -= M;
            p[i + 1] = mul(p[i], base());
        }
    }
    uint64_t get(int l, int r) const {
        uint64_t x = h[r] + M - mul(h[l], p[r - l]);
        return x >= M ? x - M : x;
    }
};
