struct LinkCut {
    struct Node { int c[2]{}, f = 0; ll v = 0, sum = 0; bool rev = false; };
    vector<Node> t;
    LinkCut(int n) : t(n+1) {}
    bool top(int x) { int f=t[x].f; return t[f].c[0]!=x && t[f].c[1]!=x; }
    void pull(int x) { t[x].sum=t[t[x].c[0]].sum+t[x].v+t[t[x].c[1]].sum; }
    void flip(int x) { if (x) swap(t[x].c[0],t[x].c[1]), t[x].rev ^= 1; }
    void push(int x) {
        if (t[x].rev) flip(t[x].c[0]), flip(t[x].c[1]), t[x].rev=false;
    }
    void rotate(int x) {
        int y=t[x].f, z=t[y].f, d=t[y].c[1]==x, b=t[x].c[!d];
        if (!top(y)) t[z].c[t[z].c[1]==y]=x;
        t[x].f=z; t[x].c[!d]=y; t[y].f=x; t[y].c[d]=b;
        if (b) t[b].f=y;
        pull(y); pull(x);
    }
    // 旋转前先沿辅助树向上找出所有祖先，再从上往下逐个下传翻转标记。否则祖先上
    // 还没下传的 rev 会让左右儿子颠倒，判断一字形还是之字形的双旋时就会选错。
    void splay(int x) {
        vector<int> path{x};
        while (!top(path.back())) path.push_back(t[path.back()].f);
        for (auto i=path.rbegin(); i!=path.rend(); ++i) push(*i);
        while (!top(x)) {
            int y=t[x].f, z=t[y].f;
            if (!top(y)) {
                bool same = (t[y].c[1]==x) == (t[z].c[1]==y);
                rotate(same ? y : x);
            }
            rotate(x);
        }
    }
    void access(int x) {
        for (int y=0, u=x; u; y=u,u=t[u].f) {
            splay(u); t[u].c[1]=y; pull(u);
            // 被换下的右儿子的父指针仍指向 u，但 u 不再把它当作辅助树中的儿子。
        }
        splay(x);
    }
    void makeRoot(int x) { access(x); flip(x); }
    int root(int x) {
        access(x); push(x);
        while (t[x].c[0]) { x=t[x].c[0]; push(x); }
        splay(x); return x;
    }
    bool link(int x,int y) {
        makeRoot(x); if (root(y)==x) return false;
        t[x].f=y; return true;
    }
    bool cut(int x,int y) {
        makeRoot(x); access(y);
        // x、y 连通时，辅助树里恰好是 x 到 y 的路径；路径上只有这两个点，边才存在。
        if (t[y].c[0]!=x || t[x].c[1]) return false;
        t[y].c[0]=t[x].f=0; pull(y); return true;
    }
    void set(int x,ll v) {
        access(x);
        t[x].v=v;
        pull(x);
    }
    ll sum(int x,int y) {
        makeRoot(x);
        access(y);
        return t[y].sum;
    }
};
