// 先放 BIT 模板。数组初始为零，树状数组记录相邻差值。
struct RangeAddPoint {
    BIT<ll> d;
    RangeAddPoint(int n) : d(n) {}
    void add(int l, int r, ll v) {  // 下标从 1 开始，区间 [l, r]
        d.add(l, v);
        d.add(r + 1, -v);  // r == n 时，BIT 不会访问 n + 1。
    }
    ll get(int i) const { return d.sum(i); }
};
