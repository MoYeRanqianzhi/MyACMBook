struct Tag {
    ll mul = 1, add = 0;
    void apply(const Tag& t) {
        // 先做原有的变换，再做 t：原有的加数也要乘上 t.mul。
        add = (add * t.mul + t.add) % MOD;
        mul = mul * t.mul % MOD;
    }
};
struct Info {
    ll sum = 0, len = 0;
    void apply(const Tag& t) { sum = (sum * t.mul + (len % MOD) * t.add) % MOD; }
};
Info operator+(const Info& a, const Info& b) {
    return {(a.sum + b.sum) % MOD, a.len + b.len};
}
