// 需要先抄上 BIT 模板。b1 存差分 d[i]，b2 存 (i - 1) * d[i]。
struct RangeAddSum {
    BIT<ll> b1, b2;
    RangeAddSum(int n) : b1(n), b2(n) {}
    void addDelta(int i, ll v) {
        if (i <= b1.n) {
            b1.add(i, v);
            b2.add(i, v * (i - 1));
        }
    }
    void add(int l, int r, ll v) {  // 下标从 1 开始，闭区间 [l, r]
        addDelta(l, v);
        addDelta(r + 1, -v);
    }
    ll prefix(int i) const { return i * b1.sum(i) - b2.sum(i); }
    ll query(int l, int r) const { return prefix(r) - prefix(l - 1); }
};
