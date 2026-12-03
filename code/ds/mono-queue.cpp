vector<ll> windowMin(const vector<ll>& a, int k) {
    deque<int> q;
    vector<ll> ans;
    for (int i = 0; i < (int)a.size(); i++) {
        // 存下标：既能判断是否已离开窗口，又能通过 a[下标] 比较大小。
        while (!q.empty() && q.front() <= i - k) q.pop_front();
        while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
        q.push_back(i);
        if (i >= k - 1) ans.push_back(a[q.front()]);
    }
    return ans;
}
