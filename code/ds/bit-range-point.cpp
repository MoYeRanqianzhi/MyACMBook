// 需要先抄上 BIT 模板。原数组初值全为 0；树状数组存差分 d[i] = a[i] - a[i - 1]。
struct RangeAddPoint {
    BIT<ll> d;
    RangeAddPoint(int n) : d(n) {}
    void add(int l, int r, ll v) {  // 下标从 1 开始，闭区间 [l, r]
        d.add(l, v);
        d.add(r + 1, -v);  // r == n 时 add(n + 1, -v) 不会修改任何位置。
    }
    ll get(int i) const { return d.sum(i); }
};
