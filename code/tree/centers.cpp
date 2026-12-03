pair<pii,vector<int>> centers(const vector<vector<int>>& g) {
    int n=sz(g); TreeOrder a(g,0);
    int u=max_element(all(a.dep))-a.dep.begin();
    TreeOrder b(g,u); int v=max_element(all(b.dep))-b.dep.begin();
    vector<int> cen;
    for (int x=0; x<n; ++x) {
        int largest=n-(a.out[x]-a.tin[x]);  // 删去 x 后父亲一侧那一块的大小
        for (int y : g[x]) if (a.par[y]==x) largest=max(largest,a.out[y]-a.tin[y]);
        if (largest<=n/2) cen.push_back(x);
    }
    return {{u,v},cen};
}
