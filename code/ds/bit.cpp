template <class T> struct BIT {
    int n;
    vector<T> t;
    BIT(int n = 0) : n(n), t(n + 1) {}
    void add(int i, T v) {
        for (; i <= n; i += i & -i) t[i] += v;
    }
    T sum(int i) const {  // [1, i]
        T s{};
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
    T query(int l, int r) const { return l > r ? T{} : sum(r) - sum(l - 1); }  // [l, r]
    // 最小的 p 使 sum(p) >= k（要求各位置非负，常用来求第 k 小）；不存在返回 n + 1
    int kth(T k) const {
        int p = 0;
        for (int pw = 1 << __lg(max(n, 1)); pw; pw >>= 1)
            if (p + pw <= n && t[p + pw] < k) p += pw, k -= t[p];
        return p + 1;
    }
};
