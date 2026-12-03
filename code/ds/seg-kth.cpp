struct CountSeg {
    int base = 1;
    vector<ll> t;
    CountSeg(int m) {
        while (base < m) base *= 2;
        t.assign(2 * base, 0);
    }
    void add(int x, ll d) {  // x 是从 1 开始的值域编号，增减出现次数。
        for (int p = base + x - 1; p; p /= 2) t[p] += d;
    }
    int kth(ll k) const {
        if (k < 1 || k > t[1]) return 0;
        int p = 1;
        while (p < base) {
            // 左子树足够就向左，否则扣除左侧元素数再向右找。
            p *= 2;
            if (k > t[p]) k -= t[p], p++;
        }
        return p - base + 1;
    }
};
