// 整个串必须由可选的正负号和十进制数字组成；有空白、多余后缀或溢出时返回 nullopt。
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
