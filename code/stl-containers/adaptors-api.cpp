// 用队列按输入顺序读，用栈按相反顺序读，两端是否一一相同？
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
