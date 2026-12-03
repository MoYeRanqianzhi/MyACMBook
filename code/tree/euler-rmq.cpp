struct EulerLCA {
    vector<int> first;
    SparseTable<pii> st;
    static vector<pii> tour(const vector<vector<int>>& g,int root,vector<int>& first) {
        struct Frame { int u, p, next; };
        vector<Frame> stk{{root,-1,0}}; vector<pii> seq{{0,root}};
        while (!stk.empty()) {
            auto& [u,p,i]=stk.back();
            if (i==sz(g[u])) {
                stk.pop_back();
                if (!stk.empty()) seq.emplace_back(sz(stk)-1,stk.back().u);
            } else {
                int v=g[u][i++]; if (v==p) continue;
                first[v]=sz(seq); seq.emplace_back(sz(stk),v);
                int parent=u; stk.push_back({v,parent,0});
            }
        }
        return seq;
    }
    EulerLCA(const vector<vector<int>>& g,int root)
        : first(sz(g)), st(tour(g,root,first)) {}
    int lca(int u,int v) const {
        auto [l,r]=minmax(first[u],first[v]); return st.query(l,r).second;
    }
};
