struct RunningMedian {
    priority_queue<ll> lo;
    priority_queue<ll, vector<ll>, greater<ll>> hi;
    void add(ll x) {
        if (lo.empty() || x <= lo.top()) lo.push(x);
        else hi.push(x);
        // lo 的元素个数等于 hi，或比 hi 多一个。
        if (lo.size() > hi.size() + 1) hi.push(lo.top()), lo.pop();
        if (lo.size() < hi.size()) lo.push(hi.top()), hi.pop();
    }
    optional<ll> median() const {
        if (lo.empty()) return nullopt;
        return lo.top();  // 元素个数为偶数时返回较小的中位数，不求平均。
    }
};
