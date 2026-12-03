struct Big {
    // 低位在前，每个元素存一个十进制数字；零只有一位。
    vector<int> a;
    explicit Big(string s = "0") {
        for (auto it = s.rbegin(); it != s.rend(); ++it) a.push_back(*it - '0');
        trim();
    }
    void trim() { while (sz(a) > 1 && a.back() == 0) a.pop_back(); }
    string str() const {
        string s;
        for (auto it = a.rbegin(); it != a.rend(); ++it) s += char('0' + *it);
        return s;
    }
    int cmp(const Big& b) const {
        if (sz(a) != sz(b.a)) return sz(a) < sz(b.a) ? -1 : 1;
        for (int i = sz(a) - 1; i >= 0; --i)
            if (a[i] != b.a[i]) return a[i] < b.a[i] ? -1 : 1;
        return 0;
    }
    Big operator+(const Big& b) const {
        Big c; c.a.clear();
        for (int i = 0, t = 0; i < max(sz(a), sz(b.a)) || t; ++i) {
            if (i < sz(a)) t += a[i];
            if (i < sz(b.a)) t += b.a[i];
            c.a.push_back(t % 10); t /= 10;
        }
        return c;
    }
    Big operator-(const Big& b) const {  // 要求本数不小于 b
        Big c = *this;
        for (int i = 0, borrow = 0; i < sz(a); ++i) {
            int t = a[i] - borrow - (i < sz(b.a) ? b.a[i] : 0);
            borrow = t < 0; c.a[i] = t + 10 * borrow;
        }
        c.trim(); return c;
    }
    Big operator*(int k) const {
        Big c; c.a.clear(); ll t = 0;
        for (int x : a) {
            t += 1LL * x * k; c.a.push_back(t % 10); t /= 10;
        }
        while (t) { c.a.push_back(t % 10); t /= 10; }
        c.trim(); return c;
    }
    Big operator*(const Big& b) const {
        Big c; c.a.assign(sz(a) + sz(b.a), 0);
        for (int i = 0; i < sz(a); ++i) {
            int t = 0;
            for (int j = 0; j < sz(b.a); ++j) {
                t += c.a[i + j] + a[i] * b.a[j];
                c.a[i + j] = t % 10; t /= 10;
            }
            c.a[i + sz(b.a)] = t;  // 更低各行的进位都在这一位之前
        }
        c.trim(); return c;
    }
    pair<Big, int> divmod(int k) const {  // 从最高位做长除法，k > 0
        Big q = *this; ll r = 0;
        for (int i = sz(a) - 1; i >= 0; --i) {
            r = 10 * r + a[i]; q.a[i] = r / k; r %= k;
        }
        q.trim(); return {q, int(r)};
    }
};
