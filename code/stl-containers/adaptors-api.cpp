// 从队列读正序，从栈读倒序，比较两个序列是否相同。
bool isMirror(const vector<int>& a) {
    stack<int> s;
    queue<int> q;
    for (int x : a) { s.push(x); q.push(x); }
    while (!q.empty()) {
        if (q.front() != s.top()) return false;
        q.pop(); s.pop();
    }
    return true;
}
