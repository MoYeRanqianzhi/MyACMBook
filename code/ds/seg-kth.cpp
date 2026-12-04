struct CountSeg {
    int base = 1;
    vector<ll> t;
    CountSeg(int m) {
        while (base < m) base *= 2;
        t.assign(2 * base, 0);
    }
    void add(int x, ll d) {  // 数值 x（1..m）的出现次数加 d，d 为负表示删除。
        for (int p = base + x - 1; p; p /= 2) t[p] += d;
    }
    int kth(ll k) const {
        if (k < 1 || k > t[1]) return 0;
        int p = 1;
        while (p < base) {
            // 左子树的个数不少于 k 就往左走，否则 k 减去左子树的个数，往右走。
            p *= 2;
            if (k > t[p]) k -= t[p], p++;
        }
        return p - base + 1;
    }
};
