// step(s,d) 返回填入数字 d 后的状态，返回 -1 表示不合法。
// accept(s,started) 判定填完时是否计数；全是前导零时表示整数 0。
template <class Step, class Accept>
ll digitCount(ll x, int states, int start, Step step, Accept accept) {
    if (x < 0) return 0;
    string a = to_string(x);
    vector memo(sz(a), vector<array<ll,2>>(states, {-1, -1}));
    auto dfs = [&](auto& self, int i, int s, bool tight, bool started) -> ll {
        if (i == sz(a)) return accept(s, started);
        ll& cache = memo[i][s][started];
        if (!tight && cache != -1) return cache;
        int hi = tight ? a[i] - '0' : 9;
        ll ans = 0;
        for (int d = 0; d <= hi; ++d) {
            bool on = started || d != 0;
            int v = on ? step(s, d) : start;
            if (v != -1) ans += self(self, i + 1, v, tight && d == hi, on);
        }
        if (!tight) cache = ans;
        return ans;
    };
    return dfs(dfs, 0, start, true, false);
}
