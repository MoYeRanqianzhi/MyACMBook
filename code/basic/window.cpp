int longestBudget(const vector<ll>& a, ll budget) {
    int l = 0, best = 0;
    ll sum = 0;
    for (int r = 0; r < sz(a); ++r) {
        sum += a[r];
        while (sum > budget) sum -= a[l++];
        best = max(best, r + 1 - l);  // [l, r+1) 是以 r 结尾的最长合法窗口
    }
    return best;
}
