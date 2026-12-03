struct Piece { int l, r; bool reverse; };  // 闭区间，reverse 为真时从 r 读到 l
vector<Piece> directedPath(const HLD& h, int u, int v) {
    vector<Piece> left, right;
    while (h.top[u] != h.top[v]) {
        int a = h.top[u], b = h.top[v];
        if (h.dep[a] >= h.dep[b]) {
            left.push_back({h.pos[a],h.pos[u],true}); u=h.par[a];
        } else {
            right.push_back({h.pos[b],h.pos[v],false}); v=h.par[b];
        }
    }
    if (h.dep[u] >= h.dep[v]) left.push_back({h.pos[v],h.pos[u],true});
    else left.push_back({h.pos[u],h.pos[v],false});
    // 终点一侧先拆出的段离终点更近，在结果里应该排在后面，所以倒着接上。
    left.insert(left.end(),right.rbegin(),right.rend()); return left;
}
