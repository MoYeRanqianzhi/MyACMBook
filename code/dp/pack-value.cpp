int packValue(ll cap, const vector<pair<ll, int>>& items) {
    int total = 0;
    for (auto [w, v] : items) total += v;
    vector<ll> f(total + 1, -1);  // -1 表示在容量内凑不出这个价值
    f[0] = 0;
    for (auto [w, v] : items) {
        for (int s = total; s >= v; --s) {
            ll prev = f[s - v];
            if (prev < 0 || w > cap - prev) continue;
            if (f[s] < 0 || prev + w < f[s]) f[s] = prev + w;
        }
    }
    for (int s = total; s > 0; --s) if (f[s] >= 0) return s;
    return 0;
}
