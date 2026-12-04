deque<int> q(3);                   // 建立含三个元素的队列
for (int& x : q) cin >> x;         // 读入普通任务的编号
q.push_front(9);                   // 紧急任务插到队首
q.push_back(6);                    // 普通任务排在队尾
int first = q.front();             // 先记下将要执行的任务
q.pop_front();                     // 从队首取走任务，pop 不返回值
int last = q.back();               // 查看最后一项
q.pop_back();                      // 取消最后一项
q[1] = first;                      // 按下标修改第二项
for (int x : q) cout << x << ' ';  // 从队首到队尾访问
