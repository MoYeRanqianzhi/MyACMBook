int avoidPatterns(const vector<string>& patterns, int len, int letters) {
    ACAM ac; vector<int> ends;
    for (const auto& s : patterns) ends.push_back(ac.add(s));
    ac.build(); int n=sz(ac.nx); vector<bool> bad(n);
    for (int v : ends) bad[v]=true;
    for (int v : ac.order) bad[v]=bad[v] || bad[ac.fail[v]];
    vector<int> dp(n); dp[0]=1;
    while (len--) {
        vector<int> next(n);
        for (int u=0; u<n; ++u) for (int c=0; c<letters; ++c) {
            int v=ac.nx[u][c]; if (bad[v]) continue;
            next[v]+=dp[u]; if (next[v]>=MOD) next[v]-=MOD;
        }
        dp.swap(next);
    }
    int ans=0;
    for (int x : dp) { ans+=x; if (ans>=MOD) ans-=MOD; }
    return ans;
}
