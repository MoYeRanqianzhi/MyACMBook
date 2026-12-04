struct SeqTreap {
    struct Node { int val, l, r, size; unsigned pri; bool rev; };
    vector<Node> t{{}}; int root = 0;
    mt19937 gen{random_device{}()};
    void flip(int p) {
        if (p) { swap(t[p].l, t[p].r); t[p].rev ^= 1; }
    }
    void push(int p) {
        if (t[p].rev) { flip(t[p].l); flip(t[p].r); t[p].rev = false; }
    }
    void pull(int p) { t[p].size = 1 + t[t[p].l].size + t[t[p].r].size; }
    pii split(int p, int k) {  // 前 k 项归左树，剩下的归右树
        if (!p) return {0, 0};
        push(p); int s = t[t[p].l].size;
        if (k <= s) {
            auto [a, b] = split(t[p].l, k); t[p].l = b; pull(p); return {a, p};
        }
        auto [a, b] = split(t[p].r, k-s-1); t[p].r = a; pull(p); return {p, b};
    }
    // 只要求 a 整段排在 b 之前，不比较两个根的值。
    int join(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (t[a].pri > t[b].pri) {
            push(a); t[a].r = join(t[a].r, b); pull(a); return a;
        }
        push(b); t[b].l = join(a, t[b].l); pull(b); return b;
    }
    void append(int x) {
        int p = sz(t); t.push_back({x, 0, 0, 1, unsigned(gen()), false});
        root = join(root, p);
    }
    void reverse(int l, int r) {
        auto [a, bc] = split(root, l); auto [b, c] = split(bc, r-l);
        flip(b); root = join(a, join(b, c));
    }
};
