struct Pack {
    int cap;
    vector<ll> f;  // f[j] 是容量不超过 j 时能获得的最大价值
    explicit Pack(int c) : cap(c), f(c + 1) {}
    void once(int w, ll v) {
        for (int j = cap; j >= w; --j) f[j] = max(f[j], f[j - w] + v);
    }
    void unlimited(int w, ll v) {
        for (int j = w; j <= cap; ++j) f[j] = max(f[j], f[j - w] + v);
    }
    void split(int w, ll v, int count) {
        count = min(count, cap / w);
        for (ll k = 1; count; k *= 2) {
            int take = min<ll>(k, count); count -= take;
            once(w * take, v * take);
        }
    }
    void group(const vector<pair<int,ll>>& items) {
        for (int j = cap; j >= 0; --j)
            for (auto [w, v] : items)
                if (w <= j) f[j] = max(f[j], f[j - w] + v);
    }
};
