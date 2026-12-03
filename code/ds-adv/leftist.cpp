struct Leftist {
    struct Node { ll key; int l, r, rank; };
    vector<Node> t{{}};
    int single(ll x) { t.push_back({x,0,0,1}); return sz(t)-1; }
    int join(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (t[b].key < t[a].key) swap(a,b);
        t[a].r = join(t[a].r,b);
        if (t[t[a].l].rank < t[t[a].r].rank) swap(t[a].l,t[a].r);
        t[a].rank = 1 + t[t[a].r].rank;  // 秩是从这个结点一直沿右儿子走到空结点的步数
        return a;
    }
    int pop(int p) { return join(t[p].l,t[p].r); }
};
