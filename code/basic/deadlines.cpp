ll deadlineProfit(vector<pii> jobs) {
    sort(all(jobs));  // (截止时刻, 收益)，每件事耗时一个单位
    priority_queue<int, vector<int>, greater<int>> kept;
    ll sum = 0;
    for (auto [d, p] : jobs) {
        kept.push(p); sum += p;
        if (sz(kept) > d) { sum -= kept.top(); kept.pop(); }
    }
    return sum;
}
