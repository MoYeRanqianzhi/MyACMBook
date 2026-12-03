struct Tag {
    ll add = 0;
    void apply(const Tag& t) { add += t.add; }
};
struct Info {
    ll mx = -LINF, len = 0;
    void apply(const Tag& t) { if (len) mx += t.add; }
};
Info operator+(const Info& a, const Info& b) {
    // 空段没有最大值，直接返回另一段，不能用 -LINF 参与比较。
    if (!a.len) return b;
    if (!b.len) return a;
    return {max(a.mx, b.mx), a.len + b.len};
}
