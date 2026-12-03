struct Cuts {
    vector<vector<pii>> g;
    vector<int> tin, low, stack, comp;
    vector<char> cut, bridge;
    vector<vector<int>> blocks;
    int timer=0, count=0;
    Cuts(int n,const vector<pii>& e) : g(n), tin(n), low(n), comp(n,-1),
        cut(n), bridge(sz(e)) {
        for (int i=0; i<sz(e); ++i) {
            auto [u,v]=e[i]; g[u].push_back({v,i}); g[v].push_back({u,i});
        }
        for (int i=0; i<n; ++i) if (!tin[i]) {
            dfs(i,-1); stack.pop_back();
            if (g[i].empty()) blocks.push_back({i});
        }
        for (int i=0; i<n; ++i) if (comp[i]<0) {
            vector<int> q{i}; comp[i]=count++;
            for (int j=0; j<sz(q); ++j) for (auto [v,id] : g[q[j]]) {
                if (!bridge[id] && comp[v]<0) comp[v]=comp[i],q.push_back(v);
            }
        }
    }
    void dfs(int u,int parentEdge) {
        tin[u]=low[u]=++timer; stack.push_back(u); int children=0;
        for (auto [v,id] : g[u]) if (id!=parentEdge) {
            if (tin[v]) low[u]=min(low[u],tin[v]);
            else {
                ++children; dfs(v,id); low[u]=min(low[u],low[v]);
                if (low[v]>tin[u]) bridge[id]=1;
                if (low[v]>=tin[u]) {
                    if (parentEdge!=-1 || children>1) cut[u]=1;
                    vector<int> block{u};  // u 可能属于多个点双，所以不从栈里弹出
                    do { block.push_back(stack.back()); stack.pop_back(); }
                    while (block.back()!=v);
                    blocks.push_back(move(block));
                }
            }
        }
    }
};
