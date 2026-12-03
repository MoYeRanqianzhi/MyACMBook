vector<int> nextGreater(const vector<ll>& a) {
    int n = a.size();
    vector<int> ans(n, -1), stk;
    for (int i = n - 1; i >= 0; i--) {
        // 相等也弹出：要找的是严格更大的数，而 i 比被弹出的下标更近。
        while (!stk.empty() && a[stk.back()] <= a[i]) stk.pop_back();
        if (!stk.empty()) ans[i] = stk.back();
        stk.push_back(i);
    }
    return ans;
}
