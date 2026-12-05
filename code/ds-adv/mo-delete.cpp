vector<int> rangeMex(const vector<int>& a, const vector<pii>& ask) {
    int n = sz(a), b = max(1, int(sqrt(n)));
    vector<int> ord(sz(ask)), ans(sz(ask)), freq(a.size() + 1);
    iota(all(ord), 0);
    auto key = [&](int i) { return pii(ask[i].first / b, -ask[i].second); };
    sort(all(ord), [&](int i, int j) { return key(i) < key(j); });
    int block = -1, base = 0, r = 0, mex = 0;
    auto del = [&](int x) {
        if (x <= n && --freq[x] == 0) mex = min(mex, x);
    };
    for (int i : ord) {
        auto [l, end] = ask[i];
        if (l / b != block) {
            block = l / b; base = block * b; r = n;
            fill(all(freq), 0);
            for (int j = base; j < n; ++j) if (a[j] <= n) ++freq[a[j]];
            mex = 0;
            while (freq[mex]) ++mex;  // n 个数不可能填满 0 到 n
        }
        while (r > end) del(a[--r]);
        int old = mex;  // 这时的频数和 mex 都对应 [base, end)
        for (int j = base; j < l; ++j) del(a[j]);
        ans[i] = mex;
        for (int j = base; j < l; ++j) if (a[j] <= n) ++freq[a[j]];
        mex = old;
    }
    return ans;
}
