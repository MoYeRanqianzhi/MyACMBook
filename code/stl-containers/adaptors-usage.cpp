stack<int> s;                                     // 栈顶是最后压入的元素
queue<int> q;                                     // 队首是最早入队的元素
for (int x; cin >> x;) {                          // 读到输入结束
    s.push(x);                                    // 压入栈顶
    q.push(x);                                    // 从队尾入队
}
while (!s.empty()) {                              // 两边放入了同样多的元素
    cout << q.front() << ' ' << s.top() << '\n';  // 正序和倒序各取一个
    q.pop();                                      // 删队首，不返回被删的值
    s.pop();                                      // 删栈顶，不能在空栈上调用
}
