pair<ll,vector<int>> assignment(const vector<vector<ll>>& w) {
    int n=sz(w); vector<ll> u(n+1),v(n+1); vector<int> p(n+1),prev(n+1);
    for (int i=1; i<=n; ++i) {
        p[0]=i; int j=0; vector<ll> slack(n+1,LINF); vector<char> used(n+1);
        do {
            used[j]=1; int row=p[j], next=0; ll delta=LINF;
            for (int k=1; k<=n; ++k) if (!used[k]) {
                ll d=-w[row-1][k-1]-u[row]-v[k];
                if (d<slack[k]) slack[k]=d, prev[k]=j;
                if (slack[k]<delta) delta=slack[k], next=k;
            }
            // 调整已走到的行和列的标号，使至少一个还没走到的列的差值变为零。
            for (int k=0; k<=n; ++k) {
                if (used[k]) u[p[k]]+=delta, v[k]-=delta;
                else slack[k]-=delta;
            }
            j=next;
        } while (p[j]);
        do { int k=prev[j]; p[j]=p[k]; j=k; } while (j);
    }
    ll sum=0; vector<int> col(n);
    for (int j=1; j<=n; ++j) col[p[j]-1]=j-1, sum+=w[p[j]-1][j-1];
    return {sum,col};
}
