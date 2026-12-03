template <int M> struct ModInt {
    int v;
    ModInt(long long x = 0) {
        x %= M;
        v = int(x < 0 ? x + M : x);
    }
    ModInt& operator+=(const ModInt& o) {
        if ((v += o.v) >= M) v -= M;
        return *this;
    }
    ModInt& operator-=(const ModInt& o) {
        if ((v -= o.v) < 0) v += M;
        return *this;
    }
    ModInt& operator*=(const ModInt& o) {
        v = int(1LL * v * o.v % M);
        return *this;
    }
    ModInt& operator/=(const ModInt& o) { return *this *= o.inv(); }
    ModInt pow(long long k) const {
        ModInt r = 1, a = *this;
        for (; k; k >>= 1, a *= a)
            if (k & 1) r *= a;
        return r;
    }
    ModInt inv() const { return pow(M - 2); }
    ModInt operator-() const { return ModInt() - *this; }
    friend ModInt operator+(ModInt a, const ModInt& b) { return a += b; }
    friend ModInt operator-(ModInt a, const ModInt& b) { return a -= b; }
    friend ModInt operator*(ModInt a, const ModInt& b) { return a *= b; }
    friend ModInt operator/(ModInt a, const ModInt& b) { return a /= b; }
    friend bool operator==(const ModInt& a, const ModInt& b) { return a.v == b.v; }
    friend ostream& operator<<(ostream& os, const ModInt& a) { return os << a.v; }
    friend istream& operator>>(istream& is, ModInt& a) {
        long long x;
        is >> x;
        a = ModInt(x);
        return is;
    }
};
using Mint = ModInt<998244353>;
