struct Bound { int u,v; ll lo,hi; };
optional<vector<ll>> circulation(int n,const vector<Bound>& edges) {
    int s=n,t=n+1; Dinic d(n+2); vector<ll> bal(n),ans; vector<int> id;
    for (auto [u,v,lo,hi] : edges) {
        id.push_back(d.add(u,v,hi-lo)); bal[u]-=lo; bal[v]+=lo;
    }
    ll need=0;
    for (int u=0; u<n; ++u) {
        if (bal[u]>0) d.add(s,u,bal[u]), need+=bal[u];
        if (bal[u]<0) d.add(u,t,-bal[u]);
    }
    if (d.flow(s,t)!=need) return nullopt;
    for (int i=0; i<sz(edges); ++i) ans.push_back(edges[i].lo+d.e[id[i]^1].cap);
    return ans;
}
