struct Pt {
    ll x = 0, y = 0;
    Pt operator+(const Pt& o) const { return {x + o.x, y + o.y}; }
    Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
    Pt operator*(ll k) const { return {x * k, y * k}; }
    bool operator<(const Pt& o) const { return tie(x, y) < tie(o.x, o.y); }
    bool operator==(const Pt& o) const { return x == o.x && y == o.y; }
};
ll dot(Pt a, Pt b) { return a.x * b.x + a.y * b.y; }
ll cross(Pt a, Pt b) { return a.x * b.y - a.y * b.x; }
ll cross(Pt o, Pt a, Pt b) { return cross(a - o, b - o); }  // > 0：o→a→b 逆时针转
vector<Pt> convexHull(vector<Pt> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = p.size(), k = 0;
    if (n < 3) return p;
    vector<Pt> h(2 * n);
    for (int i = 0; i < n; h[k++] = p[i++])
        while (k >= 2 && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
    for (int i = n - 2, t = k + 1; i >= 0; h[k++] = p[i--])
        while (k >= t && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
    h.resize(k - 1);
    return h;
}
ll area2(const vector<Pt>& poly) {  // 两倍有向面积，逆时针为正
    ll s = 0;
    for (size_t i = 0, n = poly.size(); i < n; i++)
        s += cross(poly[i], poly[(i + 1) % n]);
    return s;
}
