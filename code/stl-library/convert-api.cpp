// 整串须由可选的正负号和十进制数字组成；不接受空白、后缀或溢出。
optional<ll> parseDecimal(const string& s) {
    if (s.empty() || isspace((unsigned char)s.front())) return nullopt;
    size_t pos;
    try {
        ll x = stoll(s, &pos, 10);
        if (pos == s.size()) return x;
    } catch (const invalid_argument&) {
    } catch (const out_of_range&) {
    }
    return nullopt;
}
