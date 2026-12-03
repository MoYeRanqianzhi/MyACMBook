vector<int> bfs(const vector<vector<int>>& g, const vector<int>& start) {
    vector<int> d(sz(g),-1), q;
    for (int s : start) if (d[s]<0) d[s]=0, q.push_back(s);
    for (int i=0; i<sz(q); ++i) {
        int u=q[i];
        for (int v : g[u]) if (d[v]<0) d[v]=d[u]+1, q.push_back(v);
    }
    return d;
}
