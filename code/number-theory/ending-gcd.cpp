vector<pii> endingGcd(const vector<pii>& prev, int x) {
    vector<pii> now{{x,1}};  // 先放只含 x 的区间，再从短到长延长旧区间
    for (auto [g,c] : prev) {
        g=gcd(g,x);
        if (now.back().first==g) now.back().second+=c;
        else now.emplace_back(g,c);
    }
    return now;
}
