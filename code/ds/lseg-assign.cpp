struct Tag {
    ll value = 0;
    bool set = false;  // 用 has 区分「赋值为 0」和「没有赋值标记」。
    void apply(const Tag& t) { if (t.set) *this = t; }
};
struct Info {
    ll sum = 0, len = 0;
    void apply(const Tag& t) { if (t.set) sum = t.value * len; }
};
Info operator+(const Info& a, const Info& b) {
    return {a.sum + b.sum, a.len + b.len};
}
