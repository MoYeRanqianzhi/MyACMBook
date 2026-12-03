void bounded(vector<ll>& f, int w, ll v, int count) {
    auto old = f;
    for (int r = 0; r < w && r < sz(f); ++r) {
        deque<pair<int,ll>> q;  // (来源容量 r+h*w 中的 h, old[r+h*w] - h*v)
        for (int t = 0; t <= (sz(f) - 1 - r) / w; ++t) {
            int j = r + t * w;
            while (!q.empty() && q.front().first < t - count) q.pop_front();
            ll key = old[j] - t * v;
            while (!q.empty() && q.back().second <= key) q.pop_back();
            q.emplace_back(t, key);
            f[j] = q.front().second + t * v;
        }
    }
}
