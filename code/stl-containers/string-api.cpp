// 只在第一个等号处拆开；没有等号和等号后面为空是两种情况。
optional<pair<string, string>> splitField(const string& s) {
    auto p = s.find('=');
    if (p == string::npos) return nullopt;
    return pair{s.substr(0, p), s.substr(p + 1)};
}
