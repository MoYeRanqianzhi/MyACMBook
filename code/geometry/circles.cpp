struct Circle { D o; R r; };
// mid 是弦中点，h 是圆心到 mid 的距离，u 是沿弦方向的单位向量。
// 返回弦的两个端点；相切时只返回一个，不相交时返回空数组。
vector<D> chord(D mid, D u, R r, R h) {
    if (sgn(h-r) > 0) return {};
    if (!sgn(h-r)) return {mid};
    R w = sqrtl((r-h) * (r+h));
    return {mid - u*w, mid + u*w};
}
vector<D> circleLine(Circle c, D a, D b) {
    D u = (b-a) / abs(b-a);
    D foot = a + u * inner(c.o-a, u);
    return chord(foot, u, c.r, abs(c.o-foot));
}
// nullopt 表示两圆重合。其余情况返回零个、一个或两个交点。
optional<vector<D>> circleHit(Circle a, Circle b) {
    D v = b.o-a.o;
    R d = abs(v);
    if (!sgn(d)) {
        if (!sgn(a.r-b.r)) return nullopt;
        return vector<D>{};
    }
    if (sgn(d-a.r-b.r) > 0 || sgn(d-abs(a.r-b.r)) < 0) return vector<D>{};
    D u = v / d;
    R t = (d + (a.r-b.r)*(a.r+b.r) / d) / 2;
    D mid = a.o + t*u;
    if (!sgn(d-a.r-b.r) || !sgn(d-abs(a.r-b.r))) return vector<D>{mid};
    R w = sqrtl(max(R(0), (a.r-t)*(a.r+t)));
    D step = D(0,1)*u*w;
    return vector<D>{mid-step, mid+step};
}
