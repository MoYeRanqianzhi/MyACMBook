vector<int> topo(const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> deg(n), order;
    for (auto& es : g)
        for (int v : es) deg[v]++;
    for (int i = 0; i < n; i++)
        if (!deg[i]) order.push_back(i);
    for (int i = 0; i < (int)order.size(); i++)
        for (int v : g[order[i]])
            if (--deg[v] == 0) order.push_back(v);
    return order;
}
