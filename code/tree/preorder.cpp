struct TreeOrder {
    vector<int> par, dep, tin, out, order;
    TreeOrder(const vector<vector<int>>& g, int root)
        : par(sz(g),-1), dep(sz(g)), tin(sz(g)), out(sz(g),1) {
        vector<int> stk{root};
        while (!stk.empty()) {
            int u=stk.back(); stk.pop_back(); tin[u]=sz(order); order.push_back(u);
            for (int v : g[u]) if (v!=par[u]) {
                par[v]=u; dep[v]=dep[u]+1; stk.push_back(v);
            }
        }
        for (auto it=order.rbegin(); it!=order.rend(); ++it) {
            int u=*it;
            if (par[u]!=-1) out[par[u]]+=out[u];
            // out[u] 此时是子树大小：先加给父亲，再加上 tin[u]，变成子树区间的右端点。
            out[u]+=tin[u];
        }
    }
    bool above(int u,int v) const { return tin[u]<=tin[v] && tin[v]<out[u]; }
};
