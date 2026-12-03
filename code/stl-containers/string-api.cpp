// 在第一个等号处拆成两段。没有等号时返回 nullopt；等号后面为空时，第二段是空串。
optional<pair<string, string>> splitField(const string& s) {
    auto p = s.find('=');
    if (p == string::npos) return nullopt;
    return pair{s.substr(0, p), s.substr(p + 1)};
}
