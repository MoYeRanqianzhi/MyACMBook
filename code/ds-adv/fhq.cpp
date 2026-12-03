struct Treap {
    struct Node { int key, l, r, size; unsigned priority; };
    vector<Node> t{{}};
    mt19937 gen{random_device{}()};
    int root = 0;
    void pull(int p) { t[p].size = 1 + t[t[p].l].size + t[t[p].r].size; }
    // 键小于 x 的结点分到前一棵，其余分到后一棵。按严格小于来分，就不必计算 x - 1，
    // 最小的 int 也能作键。
    pii split(int p, ll x) {
        if (!p) return {0, 0};
        if (t[p].key < x) {
            auto [a, b] = split(t[p].r, x); t[p].r = a; pull(p);
            return {p, b};
        }
        auto [a, b] = split(t[p].l, x); t[p].l = b; pull(p);
        return {a, p};
    }
    int join(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (t[a].priority > t[b].priority) {
            t[a].r = join(t[a].r, b); pull(a); return a;
        }
        t[b].l = join(a, t[b].l); pull(b); return b;
    }
    void add(int x) {
        auto [a, b] = split(root, x);
        int p = sz(t); t.push_back({x, 0, 0, 1, unsigned(gen())});
        root = join(join(a, p), b);
    }
    bool erase(int x) {
        auto [a, bc] = split(root, x);
        auto [b, c] = split(bc, ll(x) + 1);
        bool found = b != 0;
        if (b) b = join(t[b].l, t[b].r);  // b 中的键都等于 x，只删去它的根，即一个 x
        root = join(join(a, b), c); return found;
    }
    optional<int> kth(int k) const {
        int p = root;
        while (p && k > 0) {
            int s = t[t[p].l].size;
            if (k == s + 1) return t[p].key;
            if (k <= s) p = t[p].l;
            else k -= s + 1, p = t[p].r;
        }
        return nullopt;
    }
};
