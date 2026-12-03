pair<ll, long double> calipers(const vector<Pt>& h) {
    int n = sz(h);
    auto dist2 = [](Pt a, Pt b) { return dot(a-b, a-b); };
    if (n < 2) return {0, 0};
    if (n == 2) return {dist2(h[0], h[1]), 0};
    ll diam = 0;
    long double width = numeric_limits<long double>::infinity();
    for (int i = 0, j = 1; i < n; i++) {
        int k = (i+1) % n;
        auto height = [&](int t) { return cross(h[i], h[k], h[t]); };
        while (height((j+1) % n) > height(j)) j = (j+1) % n;
        auto take = [&](int t) {
            diam = max({diam, dist2(h[i],h[t]), dist2(h[k],h[t])});
        };
        take(j);
        // 对面的支撑线可能贴着整条边，两个端点都是候选点。
        if (height((j+1) % n) == height(j)) take((j+1) % n);
        width = min(width, height(j) / sqrtl(dist2(h[i], h[k])));
    }
    return {diam, width};
}
