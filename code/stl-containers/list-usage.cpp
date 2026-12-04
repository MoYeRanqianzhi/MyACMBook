list<int> todo(4), done;              // 待办链表有四个位置，完成链表为空
for (int& x : todo) cin >> x;         // 顺着链表读入编号
auto it = next(todo.begin());         // 找到第二个结点
auto extra = todo.insert(it, 7);      // 在它前面插入 7，返回新结点的位置
done.splice(done.end(), todo, it);    // 把 it 对应的结点搬到另一条链表尾部
cout << *it << ' ';                   // 搬移后仍然能用 it 访问这个结点
extra = todo.erase(extra);            // 指向被删结点的下一项，也可能是 end()
todo.sort();                          // 链表要用成员函数排序
auto removed = todo.unique();         // 排序后去重，记录删了几个
for (int x : todo) cout << x << ' ';  // 顺序输出剩余任务
