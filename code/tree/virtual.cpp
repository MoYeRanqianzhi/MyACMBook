vector<pii> virtualTree(const HLD& h, vector<int> key) {
    auto cmp = [&](int x,int y) { return h.pos[x]<h.pos[y]; };
    sort(all(key),cmp); int k=sz(key);
    for (int i=1; i<k; ++i) key.push_back(h.lca(key[i-1],key[i]));
    sort(all(key),cmp); key.erase(unique(all(key)),key.end());
    vector<int> stk; vector<pii> tree;
    for (int u : key) {
        while (!stk.empty() && h.pos[u]>=h.pos[stk.back()]+h.siz[stk.back()])
            stk.pop_back();
        tree.emplace_back(u,stk.empty() ? -1 : stk.back()); stk.push_back(u);
    }
    return tree;
}
