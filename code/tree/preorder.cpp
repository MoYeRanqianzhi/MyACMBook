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
            out[u]+=tin[u];  // 先向父亲交出大小，再把大小换成右端点
        }
    }
    bool above(int u,int v) const { return tin[u]<=tin[v] && tin[v]<out[u]; }
};
