struct Tag {
    ll value = 0;
    bool set = false;  // 赋值为零也必须能与空标记区分。
    void apply(const Tag& t) { if (t.set) *this = t; }
};
struct Info {
    ll sum = 0, len = 0;
    void apply(const Tag& t) { if (t.set) sum = t.value * len; }
};
Info operator+(const Info& a, const Info& b) {
    return {a.sum + b.sum, a.len + b.len};
}
