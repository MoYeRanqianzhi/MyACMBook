struct Blocks {
    int b;
    vector<ll> a, tag;
    Blocks(vector<ll> v) : b(max(1, int(sqrt(v.size())))), a(v),
        tag((sz(a) + b - 1) / b) {}
    void add(int l, int r, ll d) {
        while (l < r && l % b) a[l++] += d;
        while (r - l >= b) tag[l / b] += d, l += b;
        while (l < r) a[l++] += d;
    }
    ll get(int i) const { return a[i] + tag[i / b]; }
};
