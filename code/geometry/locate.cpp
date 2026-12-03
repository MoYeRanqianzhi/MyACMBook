// 先查边界，再数向右的水平射线穿过几条边。
int locate(const vector<Pt>& p, Pt q) {
    bool inside = false;
    for (int i = 0, n = sz(p); i < n; i++) {
        Pt a = p[i], b = p[(i+1) % n];
        if (onSeg(a, b, q)) return 0;
        if (a.y > b.y) swap(a, b);
        // 每条边只数下端点，不数上端点。水平边不满足这个条件，不会被数到。
        if (a.y <= q.y && q.y < b.y && side(a,b,q) > 0) inside = !inside;
    }
    return inside ? 1 : -1;
}
