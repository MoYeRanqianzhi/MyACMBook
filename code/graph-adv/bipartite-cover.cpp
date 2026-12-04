pair<vector<bool>, vector<bool>> minCover(const Kuhn& k) {
    vector<bool> left(k.nl, true), right(k.nr, false);
    queue<int> q;
    for (int u = 0; u < k.nl; ++u)
        if (k.matchL[u] == -1) left[u] = false, q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : k.g[u]) if (v != k.matchL[u] && !right[v]) {
            right[v] = true;
            int w = k.matchR[v];  // 若右点没有匹配，从起点到这里就是一条增广路
            if (left[w]) left[w] = false, q.push(w);
        }
    }
    return {left, right};
}
