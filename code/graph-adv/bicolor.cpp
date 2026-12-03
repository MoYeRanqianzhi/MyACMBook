optional<vector<int>> bicolor(const vector<vector<int>>& g) {
    vector<int> c(sz(g),-1);
    for (int s=0; s<sz(g); ++s) if (c[s]<0) {
        vector<int> q{s}; c[s]=0;
        for (int i=0; i<sz(q); ++i) for (int v : g[q[i]]) {
            if (c[v]<0) c[v]=c[q[i]]^1, q.push_back(v);
            else if (c[v]==c[q[i]]) return nullopt;
        }
    }
    return c;
}
