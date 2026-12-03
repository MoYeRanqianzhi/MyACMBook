ll ringIndependent(const vector<vector<int>>& g, const vector<ll>& value) {
    int n = sz(g); vector<int> deg(n), q, ring;
    vector<ll> take=value, skip(n);
    for (int u=0; u<n; ++u) if ((deg[u]=sz(g[u]))==1) q.push_back(u);
    for (int uIndex=0; uIndex<sz(q); ++uIndex) {
        int u=q[uIndex]; deg[u]=0;
        for (int v : g[u]) if (deg[v]) {
            take[v]+=skip[u]; skip[v]+=max(take[u],skip[u]);
            if (--deg[v]==1) q.push_back(v);
        }
    }
    int s=find(all(deg),2)-deg.begin(), u=s, p=-1;
    do {
        ring.push_back(u);
        for (int v : g[u]) if (deg[v] && v!=p) { p=u; u=v; break; }
    } while (u!=s);
    auto chain = [&](int l,int r) {  // ring 的左闭右开区间，两端之外的相邻点都没选
        ll no=0, yes=0;
        for (int i=l; i<r; ++i) {
            int x=ring[i]; ll next=no+take[x];
            no=max(no,yes)+skip[x]; yes=next;
        }
        return max(no,yes);
    };
    int k=sz(ring);
    ll bothEndsSkip=skip[ring[1]]+skip[ring[k-1]];
    return max(skip[s]+chain(1,k), take[s]+bothEndsSkip+chain(2,k-1));
}
