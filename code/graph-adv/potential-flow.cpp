pair<ll,ll> potentialFlow(MCMF& f, int s, int t) {
    vector<ll> h(f.n); ll flow=0, cost=0;
    for (auto e : f.e) if (e.cap>0 && e.cost<0) {
        f.spfa(s,t);  // 只在初始残量图有负费用边时求一次原距离
        for (int v=0; v<f.n; ++v) if (f.dis[v]!=LLONG_MAX) h[v]=f.dis[v];
        break;
    }
    while (true) {
        vector<ll> d(f.n); vector<int> pre(f.n,-1); pre[s]=-2;  // -1 表示尚未到达
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> q;
        q.emplace(d[s]=0,s);
        while (!q.empty()) {
            auto [du,u]=q.top(); q.pop(); if (du!=d[u]) continue;
            for (int i : f.g[u]) {
                auto [v,cap,c]=f.e[i]; if (!cap) continue;
                ll nd=du+(c+h[u]-h[v]);
                if (pre[v]==-1 || nd<d[v]) { d[v]=nd; pre[v]=i; q.emplace(nd,v); }
            }
        }
        if (pre[t]<0) return {flow,cost};
        for (int v=0; v<f.n; ++v) if (pre[v]!=-1) h[v]+=d[v];
        ll add=LLONG_MAX;
        for (int v=t; v!=s; v=f.e[pre[v]^1].to) add=min(add,f.e[pre[v]].cap);
        for (int v=t; v!=s; v=f.e[pre[v]^1].to) {
            f.e[pre[v]].cap-=add; f.e[pre[v]^1].cap+=add;
        }
        flow+=add; cost+=add*(h[t]-h[s]);  // 势差给出原费用，不是约化费用
    }
}
