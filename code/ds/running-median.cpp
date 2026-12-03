struct RunningMedian {
    priority_queue<ll> lo;
    priority_queue<ll, vector<ll>, greater<ll>> hi;
    void add(ll x) {
        if (lo.empty() || x <= lo.top()) lo.push(x);
        else hi.push(x);
        // 左半边比右半边至多多一个元素，且左半边不比右半边短。
        if (lo.size() > hi.size() + 1) hi.push(lo.top()), lo.pop();
        if (lo.size() < hi.size()) lo.push(hi.top()), hi.pop();
    }
    optional<ll> median() const {
        if (lo.empty()) return nullopt;
        return lo.top();  // 偶数个时取靠小的那个，不求平均。
    }
};
