optional<ll> minCycle(vector<vector<ll>> w) {
    int n=sz(w); auto d=w; optional<ll> best;
    for (int k=0; k<n; ++k) {
        // 此时 d 的中间点都小于 k，拼出的环不会在旧路径中再经过 k。
        for (int i=0; i<k; ++i) for (int j=i+1; j<k; ++j) {
            if (d[i][j]==LINF || w[i][k]==LINF || w[k][j]==LINF) continue;
            ll x=d[i][j]+w[i][k]+w[k][j];
            if (!best || x<*best) best=x;
        }
        for (int i=0; i<n; ++i) for (int j=0; j<n; ++j) {
            if (d[i][k]!=LINF && d[k][j]!=LINF)
                d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
        }
    }
    return best;
}
