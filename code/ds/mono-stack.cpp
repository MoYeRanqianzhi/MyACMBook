vector<int> nextGreater(const vector<ll>& a) {
    int n = a.size();
    vector<int> ans(n, -1), stk;
    for (int i = n - 1; i >= 0; i--) {
        // 相等也弹出：要的是严格更大，且较近的候选不会比弹出的差。
        while (!stk.empty() && a[stk.back()] <= a[i]) stk.pop_back();
        if (!stk.empty()) ans[i] = stk.back();
        stk.push_back(i);
    }
    return ans;
}
