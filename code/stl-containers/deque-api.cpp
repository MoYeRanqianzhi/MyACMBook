// 编号为负的任务插到队首，其余排到队尾，最后按执行顺序取出。
vector<int> schedule(const vector<int>& jobs) {
    deque<int> q;
    for (int x : jobs) {
        if (x < 0) q.push_front(x);
        else q.push_back(x);
    }
    vector<int> order;
    while (!q.empty()) { order.push_back(q.front()); q.pop_front(); }
    return order;
}
