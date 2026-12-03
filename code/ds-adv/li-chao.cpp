struct LiChao {
    struct Line { ll k, b; ll at(ll x) const { return k * x + b; } };
    vector<int> xs;
    vector<optional<Line>> t;
    LiChao(vector<int> x) : xs(x) {
        sort(all(xs)); xs.erase(unique(all(xs)), xs.end()); t.resize(4 * sz(xs));
    }
    void insert(Line f, int p, int l, int r) {
        if (!t[p]) { t[p] = f; return; }
        int m = midpoint(l, r);
        if (f.at(xs[m]) < t[p]->at(xs[m])) swap(f, *t[p]);
        // 结点留下在中点处较低的直线。另一条最多只在中点的一侧更低，只需往那一侧插入。
        if (l == r) return;
        if (f.at(xs[l]) < t[p]->at(xs[l])) insert(f, 2*p, l, m);
        else if (f.at(xs[r]) < t[p]->at(xs[r])) insert(f, 2*p+1, m+1, r);
    }
    void add(ll k, ll b) { insert({k,b}, 1, 0, sz(xs)-1); }
    optional<ll> get(int x) const {
        int l = 0, r = sz(xs)-1, p = 1; optional<ll> best;
        while (t[p]) {
            ll y = t[p]->at(x);
            if (!best || y < *best) best = y;
            if (l == r) break;
            int m = midpoint(l, r);
            if (x <= xs[m]) r = m, p *= 2;
            else l = m+1, p = 2*p+1;
        }
        return best;
    }
};
