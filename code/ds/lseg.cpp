struct Tag {
    ll add = 0;
    void apply(const Tag& t) { add += t.add; }  // 在已有标记上再叠加 t
};
struct Info {
    ll sum = 0, len = 0;  // 默认值必须是合并的单位元（求最大值时 mx 取 -LINF）
    void apply(const Tag& t) { sum += t.add * len; }
};
Info operator+(const Info& a, const Info& b) { return {a.sum + b.sum, a.len + b.len}; }

struct LazySeg {
    int n;
    vector<Info> info;
    vector<Tag> tag;
    LazySeg(int n = 0) : LazySeg(vector<Info>(n, Info{0, 1})) {}
    LazySeg(const vector<Info>& a)
        : n((int)a.size()), info(4 * max<int>(1, a.size())),
          tag(4 * max<int>(1, a.size())) {
        if (n) build(1, 0, n, a);
    }
    void build(int p, int l, int r, const vector<Info>& a) {
        if (r - l == 1) return void(info[p] = a[l]);
        int m = (l + r) / 2;
        build(2 * p, l, m, a);
        build(2 * p + 1, m, r, a);
        info[p] = info[2 * p] + info[2 * p + 1];
    }
    void apply(int p, const Tag& t) { info[p].apply(t), tag[p].apply(t); }
    void push(int p) { apply(2 * p, tag[p]), apply(2 * p + 1, tag[p]), tag[p] = Tag(); }
    void modify(int p, int l, int r, int x, const Info& v) {
        if (r - l == 1) return void(info[p] = v);
        int m = (l + r) / 2;
        push(p);
        if (x < m) modify(2 * p, l, m, x, v);
        else modify(2 * p + 1, m, r, x, v);
        info[p] = info[2 * p] + info[2 * p + 1];
    }
    Info query(int p, int l, int r, int x, int y) {
        if (y <= l || r <= x) return Info();
        if (x <= l && r <= y) return info[p];
        int m = (l + r) / 2;
        push(p);
        return query(2 * p, l, m, x, y) + query(2 * p + 1, m, r, x, y);
    }
    void rangeApply(int p, int l, int r, int x, int y, const Tag& t) {
        if (y <= l || r <= x) return;
        if (x <= l && r <= y) return apply(p, t);
        int m = (l + r) / 2;
        push(p);
        rangeApply(2 * p, l, m, x, y, t);
        rangeApply(2 * p + 1, m, r, x, y, t);
        info[p] = info[2 * p] + info[2 * p + 1];
    }
    // 单点赋值
    void modify(int x, const Info& v) { modify(1, 0, n, x, v); }
    // 查询 [l, r)
    Info query(int l, int r) { return query(1, 0, n, l, r); }
    // 对 [l, r) 打标记
    void rangeApply(int l, int r, const Tag& t) { rangeApply(1, 0, n, l, r, t); }
};
