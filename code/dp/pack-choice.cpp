vector<int> packChoice(int cap, const vector<pair<int, ll>>& items) {
    Pack p(cap);
    vector<vector<bool>> take(sz(items), vector<bool>(cap + 1));
    for (int i = 0; i < sz(items); ++i) {
        auto [w, v] = items[i];
        auto prev = p.f;
        p.once(w, v);
        for (int c = w; c <= cap; ++c) take[i][c] = p.f[c] > prev[c];
    }
    vector<int> ids;
    for (int i = sz(items) - 1; i >= 0; --i) if (take[i][cap]) {
        ids.push_back(i);
        cap -= items[i].first;
    }
    reverse(all(ids));
    return ids;
}
