int treeId(const vector<vector<int>>& g,int root,map<vector<int>,int>& ids) {
    TreeOrder t(g,root); vector<int> id(sz(g));
    for (auto it=t.order.rbegin(); it!=t.order.rend(); ++it) {
        int u=*it; vector<int> key;
        for (int v : g[u]) if (t.par[v]==u) key.push_back(id[v]);
        sort(all(key));  // 儿子的顺序无关，所以排序；编号相同的儿子要都保留，不能去重
        id[u]=ids.try_emplace(key,sz(ids)+1).first->second;
    }
    return id[root];
}
