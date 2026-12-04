struct Tag { void apply(const Tag&) {} };  // 只做单点赋值，没有区间标记
struct Info {
    int sum = 0, low = 0;  // low 计入空前缀，所以不会大于零
    void apply(const Tag&) {}
};
Info bracket(char c) { return c == '(' ? Info{1, 0} : Info{-1, -1}; }
Info operator+(Info a, Info b) {
    return {a.sum + b.sum, min(a.low, a.sum + b.low)};
}
