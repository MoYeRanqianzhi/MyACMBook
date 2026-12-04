#import "../theme/theme.typ": *
#let api = ftable.with(columns: (2.35fr, 3fr, 1fr), header: ([调用], [结果与限制], [时间]))

= STL 容器手册 <sec:stl-containers>

== 迭代器：位置和边界 <sec:stl-iterators>

迭代器可以看成容器里的一个位置。`c.begin()` 指向第一个元素，`c.end()` 指向最后一个元素的下一个位置，那里没有元素。
STL 的区间都是左闭右开的 `[l, r)`，不含 `r`；`l == r` 时区间为空，所以空容器满足 `c.begin() == c.end()`。
下表中的 `it`、`l`、`r` 表示迭代器，`k` 表示步数或元素数。`T` 是元素类型，`T&` 是可写引用；从只读容器取得的元素引用、指针和迭代器都不能用来修改该元素。`difference_type` 是迭代器的有符号距离类型，实际代码可用 `auto` 接结果。
本章下标从 0 开始，$n$ 是容器当前的元素个数；表中的复杂度假定复制或比较一个元素只需 $O(1)$。

#block(breakable: false)[
#code-file("/code/stl-containers/iterator-usage.cpp", title: "迭代器的常用写法")
]

#api(
  [`iterator c.begin()`\ `iterator c.end()`], [正向遍历的起点和终点。容器为空时两者相等，不能解引用终点], [$O(1)$],
  [`const_iterator c.cbegin()`\ `const_iterator c.cend()`], [得到只读位置，不能通过它修改元素], [$O(1)$],
  [`reverse_iterator c.rbegin()`\ `reverse_iterator c.rend()`], [反向起点和终点，`++` 走向前一个元素。哈希表不支持反向遍历], [$O(1)$],
  [`size_t c.size()`\ `bool c.empty()`], [元素个数、是否为空。无符号的长度减 1 前先判空，或用主模板的 `sz(c)` 转为有符号数], [$O(1)$],
  [`iterator next(it)`\ `iterator next(it, k)`\ `iterator prev(it)`\ `iterator prev(it, k)`], [返回从 `it` 朝末尾或开头移动 `k` 步的位置，默认一步。原位置不变。往开头走需要双向迭代器], [见下文],
  [`void advance(it, k)`], [直接移动 `it`。正数向末尾，负数向开头，可以停在末尾但不能越界], [见下文],
  [`difference_type distance(l, r)`], [从 `l` 到 `r` 的有符号步数。除随机访问迭代器外，必须能从 `l` 用零次或多次递增到达 `r`], [见下文],
)

`vector`、`array`、`deque` 和 `string` 支持随机访问：移动 $k$ 步、两个位置相减都是 $O(1)$。链表和有序集合只能一步一步走，
耗时与步数成正比；哈希表只能向后走。求两个位置之间的距离时，两个迭代器必须属于同一个容器。

#block(breakable: false)[
#code-file("/code/stl-containers/iterator-api.cpp", title: "倒着取最后 k 个元素（k 非负）")
]
#usage[`lastFirst({2, 5, 8}, 2)` 得到 `{8, 5}`。正向遍历的标准写法是 `for (auto it = c.begin(); it != c.end(); ++it)`。]

#pagebreak(weak: true)
== 顺序容器：vector、array、deque 和 list <sec:stl-sequence>

=== vector：默认首选的动态数组

元素在内存里连续存放，按下标访问是 $O(1)$，在末尾添加元素均摊 $O(1)$。下面先列出比赛里最常用的写法，
再按函数列出参数和返回值。常用写法会复制前两项，因此要求 `n >= 2`、`m >= 0`。表中 `T` 是元素类型（`vector<int>` 里的 `int`），`it`、`l`、`r` 是迭代器，`k` 是个数。

#code-file("/code/stl-containers/vector-usage.cpp", title: "vector 的常用写法")

#api(
  [`vector<T> v;`\ `vector<T> v(k);`\ `vector<T> v(k, x);`\ `vector<T> v = {a, b, c};`\ `vector<T> v(l, r);`], [空数组；`k` 个默认值（整数为 0）；`k` 个 `x`；列出的元素；复制迭代器区间 `[l, r)`], [$O(k)$],
  [`T& v[i]`\ `T& v.at(i)`], [下标为 `i` 的元素，可以读也可以赋值。下标必须在 `[0, v.size())` 内；`at` 越界时抛出异常，`[]` 不检查], [$O(1)$],
  [`T& v.front()`\ `T& v.back()`\ `T* v.data()`], [第一个、最后一个元素，数组不能为空；`data()` 返回指向第一个元素的指针], [$O(1)$],
  [`size_t v.size()`\ `bool v.empty()`], [元素个数、是否为空。`size()` 是无符号数，参与减法前先转成 `int`：写 `sz(v)`], [$O(1)$],
  [`void v.push_back(x)`\ `T& v.emplace_back(args...)`], [在末尾添加 `x`；`emplace_back` 用参数直接构造，例如 `vector<pii> e; e.emplace_back(1, 2);`。空间不够时会整体搬到更大的空间], [均摊 $O(1)$],
  [`void v.pop_back()`], [删除最后一个元素，不返回它的值；数组不能为空。要用这个值，先读 `v.back()` 再删], [$O(1)$],
  [`iterator v.insert(it, x)`\ `iterator v.insert(it, k, x)`], [在 `it` 前插入一个 `x`，或 `k` 个 `x`；返回第一个新元素的位置，`k == 0` 时返回 `it`。`v.insert(v.begin(), x)` 插到开头], [$O(n+k)$],
  [`iterator v.erase(it)`\ `iterator v.erase(l, r)`], [删除 `it` 处的元素，或区间 `[l, r)`；返回被删部分后面的位置（可能是 `end()`）。删下标 `i`：`v.erase(v.begin() + i)`], [$O(n)$],
  [`void v.resize(k)`\ `void v.resize(k, x)`], [把长度改为 `k`：变短时删掉多出的部分，变长时补默认值或 `x`。原有的前面部分不变], [$O(n+k)$],
  [`void v.assign(k, x)`\ `void v.assign(l, r)`], [把整个数组换成 `k` 个 `x`，或换成区间 `[l, r)` 的副本。多组数据时常用 `v.assign(n, 0)` 清空并重设长度], [$O(n+k)$],
  [`void v.clear()`\ `void v.swap(w)`], [清空所有元素，但不释放空间；与另一个同类型数组交换全部内容], [$O(n)$、$O(1)$],
  [`void v.reserve(k)`\ `size_t v.capacity()`], [预留至少 `k` 个元素的空间，长度不变；查看已分配的空间能放几个元素], [$O(n)$、$O(1)$],
  [`v == w`、`v < w`], [逐个元素比较，按字典序比大小。两个数组可以直接当作 `map` 的键或排序的元素], [$O(n)$],
)

#block(breakable: false)[
#code-file("/code/stl-containers/vector-api.cpp", title: "删除一段并取出后面的元素（0 ≤ i ≤ 长度，k 非负）")
]
#warn[空间不够而整体搬家时，所有迭代器、指针和引用都会失效。没有搬家时，插入点或删除点及其后面的位置也会失效，包括原来的 `end()`。
遍历时删除元素要写 `it = v.erase(it)`，用返回值继续遍历；这一轮不要再执行 `++it`。]

=== array：长度在编译时就确定的数组

`array<int, 4> a{};` 建立四个 0，长度不能改变。它适合存坐标、固定大小的计数表，可以整体赋值，也可以直接按字典序比较。
只写 `array<int, 4> a;` 而不加 `{}` 时，局部变量里的整数没有初值。

#block(breakable: false)[
#code-file("/code/stl-containers/array-usage.cpp", title: "array 的常用写法")
]

#api(
  [`array<T, N> a{};`\ `array<T, N> a = {x, y};`], [长度 `N` 是常数。没有列出的元素用默认值填满，整数为 0], [$O(N)$],
  [`T& a[i]`\ `T& a.at(i)`\ `T* a.data()`], [读写下标 `i`，`at` 越界时抛异常。`data()` 给出连续存储的起点，长度为 0 时不能解引用], [$O(1)$],
  [`T& a.front()`\ `T& a.back()`\ `size_t a.size()`], [取首尾要求 `N > 0`。长度总是 `N`], [$O(1)$],
  [`void a.fill(x)`\ `void a.swap(b)`], [全部设为 `x`；与同类型数组 `b` 逐项交换。原来的迭代器仍指向原来那一格], [$O(N)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/array-api.cpp", title: "统计只含数字的字符串")
]

=== deque：两端都要增删，还要按下标访问

`deque<int> q;` 在队首、队尾添加和删除元素，以及按下标访问，都是 $O(1)$。它分成若干段存储，所以不能把第一个元素的地址当成一整段数组来用。

#block(breakable: false)[
#code-file("/code/stl-containers/deque-usage.cpp", title: "deque 的常用写法")
]

#api(
  [`deque<T> q;`\ `deque<T> q(k);`\ `deque<T> q(k, x);`\ `deque<T> q(l, r);`\ `deque<T> q = {a, b};`], [建空队列，或放入 `k` 个默认值、`k` 个 `x`、区间 `[l, r)` 中的元素、列出的初值], [与元素数成正比],
  [`void q.push_front(x)`\ `void q.push_back(x)`\ `T& q.emplace_front(args...)`\ `T& q.emplace_back(args...)`], [在队首、队尾放入 `x`，或用给出的参数直接构造新元素并返回它的引用], [$O(1)$],
  [`void q.pop_front()`\ `void q.pop_back()`], [删除队首、队尾，不返回值。队列不能为空], [$O(1)$],
  [`T& q.front()`\ `T& q.back()`\ `T& q[i]`\ `T& q.at(i)`], [读写队首、队尾或下标 `i` 的元素。位置必须存在，`at` 越界时抛异常], [$O(1)$],
  [`iterator q.insert(it, x)`\ `iterator q.erase(it)`\ `iterator q.erase(l, r)`], [在 `it` 前插入并返回新位置。删除一个元素或区间后，返回被删部分之后的位置，可能是 `end()`], [$O(n)$],
  [`void q.resize(k)`\ `void q.resize(k, x)`\ `void q.clear()`], [长度改为 `k`，不足的部分补默认值或 `x`。`clear` 删除全部元素], [$O(n+k)$、$O(n)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/deque-api.cpp", title: "紧急任务排到队首")
]
#warn[在两端添加元素后，所有迭代器失效，但指向原有元素的引用仍然有效。删除队首且队列仍非空时，只有被删的元素失效；
删除队尾元素时，原来的 `end()` 也会失效。在中间插入或删除后，迭代器和引用都要重新获取。]

=== list：已知位置时插入、删除和搬移

`list<int> a;` 是双向链表，不能写 `a[i]`。已经拿到位置时，插入和删除都是 $O(1)$；但要找到第 $k$ 个元素，得从头走 $k$ 步。
插入和搬移不会让其他结点的迭代器失效，删除只让被删的结点失效。

#block(breakable: false)[
#code-file("/code/stl-containers/list-usage.cpp", title: "list 的常用写法")
]

#api(
  [`list<T> a;`\ `list<T> a(k);`\ `list<T> a(k, x);`\ `list<T> a(l, r);`\ `list<T> a = {x, y};`], [建空链表，或用 `k` 个默认值、`k` 个 `x`、区间 `[l, r)`、列出的元素初始化], [与结点数成正比],
  [`T& a.front()`\ `T& a.back()`], [读取或修改第一个、最后一个元素，链表不能为空], [$O(1)$],
  [`void a.push_front(x)`\ `void a.push_back(x)`\ `void a.pop_front()`\ `void a.pop_back()`], [在两端添加 `x` 或删除一项。删除前先确认链表不空], [$O(1)$],
  [`iterator a.insert(it, x)`\ `iterator a.erase(it)`\ `iterator a.erase(l, r)`], [在 `it` 前插入，返回新结点的位置。删除一个或一段结点，返回其后的位置（可能是 `end()`）], [单项 $O(1)$；区间按长度],
  [`void a.splice(it, b)`\ `void a.splice(it, b, p)`\ `void a.splice(it, b, l, r)`], [把另一条链表 `b` 的全部结点、结点 `p` 或 `[l, r)` 接到 `it` 前。指向搬走结点的迭代器随结点转到 `a`], [前两种 $O(1)$；区间按长度],
  [`void a.sort()`\ `void a.sort(cmp)`\ `void a.reverse()`], [稳定排序，默认升序，自定比较写法见 @sec:stl-algorithm。`reverse` 就地反转], [排序 $O(n log n)$；反转 $O(n)$],
  [`size_t a.unique()`\ `size_t a.remove(x)`], [相邻的相同值只留第一个；删除所有等于 `x` 的元素。均返回删除个数], [$O(n)$],
  [`void a.merge(b)`\ `void a.merge(b, cmp)`], [把另一条长度为 $m$ 的链表 `b` 合并进来，之后 `b` 为空。两条链表必须都已按同一比较规则排好], [$O(n+m)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/list-api.cpp", title: "把一项任务从待办移到已完成")
]

#pagebreak(weak: true)
== string：字符、子串和查找 <sec:stl-string>

`string s(n, 'a');` 建立由 $n$ 个 `a` 组成的字符串。`string` 按字节存储：英文字母和数字各占一个位置，常见汉字在 UTF-8 中占三个字节，也有占四个字节的汉字。
下表中 `p` 是起始下标，`k` 是长度（不是右端点），`t` 的长度是 $m$。省略查找起点时，`s.find(t)` 从头往后找，`s.rfind(t)` 从尾往前找。

#block(breakable: false)[
#code-file("/code/stl-containers/string-usage.cpp", title: "string 的常用写法")
]

#api(
  [`string s;`\ `string s(k, c);`\ `string s(t);`\ `string s(l, r);`], [建空串、`k` 个字符 `c`、字符串 `t` 的副本，或复制迭代器区间 `[l, r)`], [与新串长度成正比],
  [`istream& getline(in, s)`\ `istream& getline(in, s, c)`], [从输入流 `in` 读到换行符或字符 `c`，分隔符读走但不写进 `s`。用 `while (getline(cin, s))` 逐行读], [按读取长度],
  [`size_t s.size()`\ `size_t s.length()`\ `bool s.empty()`], [前两个都返回字节数，不含末尾的空字符；后者判断串是否为空], [$O(1)$],
  [`char& s[i]`\ `char& s.at(i)`\ `char& s.front()`\ `char& s.back()`], [读写已有字符，`at` 越界时抛异常。取首尾时串不能为空], [$O(1)$],
  [`const char* s.c_str()`\ `char* s.data()`], [指向以空字符结尾的连续存储区。中间若有空字符，C 字符串函数会提前停止], [$O(1)$],
  [`void s.swap(t)`\ `void s.push_back(c)`\ `void s.pop_back()`], [与 `t` 交换；在末尾添加 `c`；删除末字符。删除前串不能为空], [添加均摊 $O(1)$，其余 $O(1)$],
  [`string& s += c`\ `string& s += t`\ `string& s.append(t)`\ `string& s.append(k, c)`\ `string s + t`], [在末尾追加一个字符、一个串或 `k` 个相同的字符。只有 `+` 生成新串], [单字符均摊 $O(1)$；其余 $O(n+m+k)$],
  [`string& s.assign(k, c)`\ `void s.resize(k)`\ `void s.resize(k, c)`\ `void s.clear()`], [改为 `k` 个 `c`；把长度改为 `k`，变长时补空字符或 `c`；清空], [$O(n+k)$],
  [`void s.reserve(k)`\ `size_t s.capacity()`], [预留至少 `k` 个字符的空间，长度不变；查看当前容量], [$O(n)$、$O(1)$],
  [`string s.substr()`\ `string s.substr(p)`\ `string s.substr(p, k)`], [复制全串、从 `p` 到末尾、从 `p` 开始最多 `k` 个字符。`p` 等于长度时得到空串，大于长度则抛异常], [按复制长度],
  [`string& s.insert(p, t)`\ `string& s.erase(p)`\ `string& s.erase(p, k)`\ `string& s.replace(p, k, t)`], [在 `p` 前插入 `t`。从 `p` 删到末尾或最多删 `k` 个字符。替换时把删掉的部分换成 `t`。`p` 可等于串长], [$O(n+m)$],
  [`size_t s.find(t)`\ `size_t s.find(t, p)`\ `size_t s.rfind(t)`\ `size_t s.rfind(t, p)`], [找子串 `t` 的起点，也可以把 `t` 换成单个字符。正向找下标不小于 `p` 的首个匹配，反向找不大于 `p` 的最后匹配。找不到都返回 `string::npos`], [单字符 $O(n)$，子串 $O(n m)$],
  [`size_t s.find_first_of(t)`\ `size_t s.find_first_of(t, p)`\ `size_t s.find_last_of(t)`\ `size_t s.find_last_of(t, p)`], [从 `p` 开始往后或往前找属于字符集 `t` 的字符，返回下标。省略 `p` 时分别从头、尾找。找不到返回 `string::npos`], [$O(n m)$],
  [`size_t s.find_first_not_of(t)`\ `size_t s.find_first_not_of(t, p)`\ `size_t s.find_last_not_of(t)`\ `size_t s.find_last_not_of(t, p)`], [方向和起点同上，改找不属于 `t` 的字符。找不到返回 `string::npos`], [$O(n m)$],
  [`int s.compare(t)`\ `bool s.starts_with(t)`\ `bool s.ends_with(t)`], [比较结果的负、零、正分别表示小于、等于、大于。后两者判断 `t` 是否为前缀、后缀], [$O(m)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/string-api.cpp", title: "在分隔符处拆成两段")
]
#usage[`splitField("x=a=b")` 得到 `{"x", "a=b"}`。查找的结果要用 `auto` 或 `size_t` 保存，并先确认它不是 `npos` 再加 1，
否则 `npos + 1` 会变成 0。`s[i] = c` 只修改一个字符，不会让迭代器和引用失效；插入、删除或替换子串之后，要重新获取位置和指针。]

== stack、queue 和 priority_queue <sec:stl-adaptors>

`stack<int> s;` 是后进先出的栈，`queue<int> q;` 是先进先出的队列。两者内部默认用 `deque` 存储，只提供压入、弹出和查看两端的操作，
不能遍历。如果需要查看中间的元素，就直接用 `deque`。

#block(breakable: false)[
#code-file("/code/stl-containers/adaptors-usage.cpp", title: "栈和队列的常用写法")
]

#api(
  [`stack<T> s;`\ `queue<T> q;`], [建立空栈或空队列，默认都用 `deque<T>` 保存元素], [$O(1)$],
  [`void s.push(x)`\ `T& s.emplace(args...)`\ `T& s.top()`\ `void s.pop()`], [在栈顶放入 `x`，或用所给参数直接构造并返回引用。`top` 读写栈顶，`pop` 删除栈顶，不返回值], [$O(1)$],
  [`void q.push(x)`\ `T& q.emplace(args...)`\ `void q.pop()`], [两种插入都从队尾入队，`emplace` 返回新元素的引用。`pop` 从队首删除，不返回值], [$O(1)$],
  [`T& q.front()`\ `T& q.back()`], [最早入队和最晚入队的元素], [$O(1)$],
  [`size_t s.size()`\ `size_t q.size()`\ `bool s.empty()`\ `bool q.empty()`], [元素个数、是否为空。读写栈顶、队首队尾和弹出之前，都要确认不为空], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/adaptors-api.cpp", title: "用栈和队列比较正序与倒序")
]

需要反复取出最大值或最小值时，用堆。`priority_queue<int> h;` 是大根堆，堆顶是最大值；小根堆要写成
`priority_queue<int, vector<int>, greater<int>> h;`。自定义比较器 `cmp(a, b)` 返回 `true` 表示 `a` 比 `b` 晚出堆，
必须用严格比较，不能用 `>=`。比较器结构体的完整写法在本节末尾，排序用的 lambda 见 @sec:stl-algorithm。

#block(breakable: false)[
#code-file("/code/stl-containers/heap-usage.cpp", title: "优先队列的常用写法")
]

#api(
  [`priority_queue<T> h;`\ `priority_queue<T, C, Cmp> h;`], [默认是大根堆。`C` 通常是 `vector<T>`，`Cmp` 是比较器类型，小根堆用 `greater<T>`], [空堆 $O(1)$],
  [`void h.push(x)`\ `void h.emplace(args...)`], [插入 `x` 或用参数直接构造。比如二元组可以写 `h.emplace(d, v)`，不保证其余元素有序], [均摊 $O(log n)$],
  [`const T& h.top()`\ `void h.pop()`], [读取或删除堆顶，堆不能为空。还要用它的值时先复制下来], [$O(1)$、$O(log n)$],
  [`bool h.empty()`\ `size_t h.size()`], [判断是否为空、读取元素个数。不能按值查找或删除堆顶以外的元素], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/heap-api.cpp", title: "自定义出堆顺序：代价小的先出，代价相同时编号小的先出")
]
#usage[执行 `JobQueue h; h.push({4, 7}); h.push({4, 2});` 后，`h.top().id` 是 2。`top()` 返回的是引用，
下一次插入或弹出之后，这个引用就可能失效，所以后面还要用的值应先复制下来。]

== set 和 multiset：有序的键 <sec:stl-set>

`set<int> s;` 中每个值只保留一份；`multiset<int>` 允许重复。两者都按从小到大的顺序遍历，适合在不断插入、删除的同时求前驱、后继和最小值。
元素不能直接修改，要先删除再插入新值。需要求排名或第 $k$ 小时，用 @tpl:pbds 的排名树。下表中 $k$ 是找到或删除的元素个数。

#block(breakable: false)[
#code-file("/code/stl-containers/set-usage.cpp", title: "set 和 multiset 的常用写法")
]

#api(
  [`set<K> s;`\ `multiset<K> ms;`\ `set<K> s(l, r);`\ `multiset<K> ms(l, r);`], [`K` 是键的类型。建空集合，或插入区间 `[l, r)` 的所有键。也可用花括号列出初值], [空 $O(1)$；建表 $O(n log n)$],
  [`pair<iterator, bool> s.insert(x)`\ `pair<iterator, bool> s.emplace(args...)`\ `iterator ms.insert(x)`\ `iterator ms.emplace(args...)`], [按键 `x` 插入，或用参数构造键。`set` 返回位置与是否插入成功，重复时位置指向原元素。`multiset` 总是插入并返回新位置], [$O(log n)$],
  [`iterator s.find(x)`\ `bool s.contains(x)`\ `size_t s.count(x)`], [查找等于 `x` 的键、判断是否存在、统计个数。找不到时分别返回 `end()`、`false`、0。两种集合都能调用], [前两种 $O(log n)$，计数 $O(log n+k)$],
  [`iterator s.lower_bound(x)`\ `iterator s.upper_bound(x)`\ `pair<iterator, iterator> s.equal_range(x)`], [返回第一个不小于 `x`、第一个大于 `x` 的位置，或同时返回两者。没有相应位置时为 `end()`，没有等于 `x` 的元素时两端相等], [$O(log n)$],
  [`size_t s.erase(x)`\ `iterator s.erase(it)`\ `iterator s.erase(l, r)`\ `void s.clear()`], [按键删所有匹配并返回个数。按位置或区间删除，返回其后的位置，可能是 `end()`；不能删除 `end()` 处的元素。`clear` 删光], [键或区间 $O(log n+k)$；单位置均摊 $O(1)$；清空 $O(n)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/set-api.cpp", title: "找不超过预算的最高报价并拿走一份")
]
#warn[`s.erase(s.find(x))` 只能在 `x` 存在时使用，因为不能删除 `end()`。`set`、`multiset`、`map`、`multimap` 插入元素时，原有的迭代器都不会失效；
删除时只有被删的元素失效。在 `set` 上找下界要写 `s.lower_bound(x)`；如果写成 `lower_bound(s.begin(), s.end(), x)`，
迭代器只能一步一步移动，会退化成 $O(n)$。]

== map 和 multimap：有序的键值对 <sec:stl-map>

`map<int, int> mp;` 给每个键对应一个值；`multimap<int, int> mm;` 允许同一个键有多条记录。两者都按键从小到大排序。
迭代器 `it` 指向一个键值对：`it->first` 是键，不能修改；`it->second` 是值，可以修改。

#block(breakable: false)[
#code-file("/code/stl-containers/map-usage.cpp", title: "map 和 multimap 的常用写法")
]

#api(
  [`map<K, V> mp;`\ `multimap<K, V> mm;`\ `map<K, V> mp(l, r);`\ `multimap<K, V> mm(l, r);`], [`K` 是键类型，`V` 是值类型。建空表或从键值对区间初始化。也可写 `map<int, int> mp = {{4, 2}};`], [空 $O(1)$；建表 $O(n log n)$],
  [`V& mp[k]`\ `V& mp.at(k)`], [返回键 `k` 对应值的引用。没有这个键时，`[]` 插入默认值（整数为 0），`at` 抛异常。`multimap` 没有这两种操作], [$O(log n)$],
  [`pair<iterator, bool> mp.insert({k, v})`\ `pair<iterator, bool> mp.emplace(k, v)`\ `iterator mm.insert({k, v})`\ `iterator mm.emplace(k, v)`], [`map` 返回位置与是否插入，已有键不覆盖。`multimap` 总是插入并返回新位置], [$O(log n)$],
  [`pair<iterator, bool> mp.try_emplace(k, args...)`\ `pair<iterator, bool> mp.insert_or_assign(k, v)`], [没有键 `k` 时，用参数构造值或存入 `v`。已有键时，前者跳过，后者覆盖。返回位置，布尔值仅在插入时为真], [$O(log n)$],
  [`iterator mp.find(k)`\ `bool mp.contains(k)`\ `size_t mp.count(k)`], [返回位置、是否存在、出现次数。找不到时分别为 `end()`、`false`、0。`multimap` 也能调用], [$O(log n)$，计数再加匹配数],
  [`iterator mp.lower_bound(k)`\ `iterator mp.upper_bound(k)`\ `pair<iterator, iterator> mm.equal_range(k)`], [键不小于 `k`、大于 `k` 的首个位置，不存在时为 `end()`。`equal_range` 同时返回两端，没有匹配时两端相等。两种表都支持这三种查询], [$O(log n)$],
  [`size_t mp.erase(k)`\ `iterator mp.erase(it)`\ `iterator mp.erase(l, r)`\ `void mp.clear()`], [两种表都可按键删除全部匹配并返回个数。按有效位置或区间删除时，返回被删部分之后的位置。`clear` 删光], [键或区间 $O(log n)$ 加删除数；单位置均摊 $O(1)$；清空 $O(n)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/map-api.cpp", title: "统计每个键出现的次数，并记下出现的下标")
]
#usage[`indexKeys({4, 1, 4})` 中键 4 的计数是 2；在 `multimap` 里，键 4 的两条记录依次是下标 0 和 2。同一个键的多条记录按插入的先后排列。]

== unordered_map 和 unordered_set：只按键查找 <tpl:chash>

`unordered_map` 存键值对，`unordered_set` 只存键。它们根据键的哈希值把元素分到不同的桶里，遍历顺序不确定，也不能求前驱和后继。
下表以整数键为准：每次按键操作平均 $O(1)$，最坏 $O(n)$。

#block(breakable: false)[
#code-file("/code/stl-containers/unordered-usage.cpp", title: "哈希表的常用写法")
]

#api(
  [`unordered_map<K, V, H> mp;`\ `unordered_set<K, H> s;`], [`K`、`V` 分别是键和值的类型，`H` 是哈希函数类型。省略 `H` 时使用默认哈希。例子里的 `SafeHash` 定义在本节后面], [空表 $O(1)$],
  [`V& mp[k]`\ `V& mp.at(k)`], [返回对应值的引用。没有这个键时，`mp[k]` 插入默认值，`at` 则抛出异常], [平均 $O(1)$，最坏 $O(n)$],
  [`pair<iterator, bool> mp.emplace(k, v)`\ `pair<iterator, bool> mp.insert({k, v})`\ `pair<iterator, bool> s.insert(k)`], [只在键不存在时插入，返回新元素或原元素的位置，以及是否真的插入了], [平均 $O(1)$，最坏 $O(n)$],
  [`iterator mp.find(k)`\ `bool mp.contains(k)`\ `size_t mp.count(k)`], [返回位置、是否存在、出现次数（0 或 1）。找不到时分别为 `end()`、`false`、0。集合也有这三个成员], [平均 $O(1)$，最坏 $O(n)$],
  [`size_t mp.erase(k)`\ `iterator mp.erase(it)`], [两种容器都可按键或有效位置删除。前者返回删除数，后者返回下一个位置，可能是 `end()`], [平均 $O(1)$，最坏 $O(n)$],
  [`void mp.max_load_factor(f)`\ `void mp.reserve(k)`\ `void mp.clear()`], [`f` 是正的最大平均桶负载。预留空间时，`k` 是预计的元素总数。重新分桶后迭代器失效，引用仍有效。两种表均可清空], [设负载 $O(1)$；分桶平均 $O(n)$，最坏 $O(n^2)$；清空 $O(n)$],
)

如果很多键落进同一个桶，查找一个键就要在这个桶里逐个比较。整数的默认哈希值就是它本身，桶数的取法也是固定的，
所以出题人或 Codeforces 上的 hack 者可以专门构造一批落进同一个桶的键，让连续插入退化成 $O(n^2)$。下面的模板先给键加上
一个每次运行都不同的随机种子，再把各位打乱，让别人难以预先选出落进同一个桶的键。它只能防住专门构造的数据，
不能保证每次操作都快；题目要求最坏情况也是对数时间时，应改用 `map` 或 `set`。

#block(breakable: false)[
#code-file("/code/stl-containers/chash.cpp", prefix: "chash", title: "给整数键加上随机扰动")
]
#block(breakable: false)[
#code-file("/code/stl-containers/unordered-api.cpp", title: "记录每个数第一次出现的下标")
]
#usage[`firstSeen({7, 4, 7})` 中键 7 对应下标 0。插入时如果触发了重新分桶，旧的迭代器就不能再用；没有重新分桶时，原来的位置仍然有效。
删除时只有被删的元素失效。]

== pair、tuple 和 bitset <sec:stl-values>

=== pair 和 tuple：把几个字段当成一个值

两个字段用 `pair`，三个或更多用 `tuple`。它们默认按字典序比较：先比第一项，相同时再比下一项。字段都是整数时，
构造、读取和比较都是 $O(1)$。

#block(breakable: false)[
#code-file("/code/stl-containers/tuple-usage.cpp", title: "pair 和 tuple 的常用写法")
]

#api(
  [`pair<A, B> p{x, y};`\ `pair<A, B> make_pair(x, y)`\ `A p.first`\ `B p.second`], [`x`、`y` 分别是类型 `A`、`B` 的普通值。成员是可以直接赋值的字段，不是函数], [$O(1)$],
  [`tuple<A, B, C> t{x, y, z};`\ `tuple<A, B, C> make_tuple(x, y, z)`\ `B& get<1>(t)`], [三个字段可以不同类型，`get<i>` 的下标从 0 开始，必须是常数。对非只读左值取出的字段可赋值], [$O(1)$],
  [`tuple<A&, B&> tie(x, y)`], [把已有变量绑成引用元组，可用 `tie(x, y) = p` 拆包，也可直接比较。`tie(x, ignore, z) = t` 跳过第二项], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/tuple-api.cpp", title: "按多个字段的字典序取最小记录")
]

=== bitset：一次处理一整排 0 和 1

`bitset<N> b;` 的每一位初始都是 0，`N` 必须是编译时就确定的常数。最右边一位的下标是 0。用一位表示一个状态时，
一次按位或运算就能合并一整排状态。下表按一次处理 64 位估算，$B = ceil(N \/ 64)$。

#block(breakable: false)[
#code-file("/code/stl-containers/bitset-usage.cpp", title: "bitset 的常用写法")
]

#api(
  [`bitset<N> b;`\ `bitset<N> b(v);`\ `bitset<N> b(s);`], [默认全 0，也可用无符号整数 `v` 的低位或二进制串 `s` 初始化。位串恰有 `N` 位时，最右字符对应第 0 位], [整数 $O(B)$；位串 $O(N)$],
  [`reference b[i]`\ `bool b.test(i)`\ `bitset<N>& b.set(i)`\ `bitset<N>& b.set(i, value)`\ `bitset<N>& b.reset(i)`\ `bitset<N>& b.flip(i)`], [`[]` 返回可以赋值的代理，只读位集则返回 `bool`。`test` 取值；单参数 `set` 置 1，双参数按布尔值设置；`reset` 清零，`flip` 取反。下标在 `[0, N)`，除 `[]` 外越界都会抛异常], [$O(1)$],
  [`bitset<N>& b.set()`\ `bitset<N>& b.reset()`\ `bitset<N>& b.flip()`], [所有位置 1、清零、取反，返回位集本身], [$O(B)$],
  [`size_t b.count()`\ `bool b.any()`\ `bool b.none()`\ `bool (b.all)()`], [返回 1 的个数、是否有 1、是否全 0、是否全 1。最后一种加括号，是为了避开主模板的 `all(x)` 宏], [$O(B)$],
  [`bitset<N> b & c`\ `bitset<N> b | c`\ `bitset<N> b ^ c`\ `bitset<N> ~b`], [两个位集按位与、或、异或，或对一个位集取反。不改原值，要原地合并则写 `b |= c`], [$O(B)$],
  [`bitset<N> b << k`\ `bitset<N> b >> k`], [向高位或低位移动 `k` 位，空位补 0，移出去的位丢弃。`k >= N` 时结果全为 0], [$O(B)$],
  [`string b.to_string()`\ `unsigned long long b.to_ullong()`], [转成高位在前的字符串，或转成无符号整数。整数装不下时抛异常], [$O(N)$、$O(B)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/bitset-api.cpp", title: "用一次左移更新能凑出的重量（重量非负）")
]
#usage[`reachable({2, 3})` 的结果中只有第 0、2、3、5 位是 1。如果重量之和可能超过 63，要把 `bitset` 的位数开大，不能把重量对 64 取模。]

== 容器选择对照表 <sec:stl-choice>

#ftable(columns: (1.6fr, 1.4fr, 2.3fr), header: ([题目要做什么], [先选哪个], [判断依据]),
  [读入、排序、按下标反复访问], [`vector` / `array`], [长度由输入决定时用前者，编译时就确定时可以用后者],
  [两端都要进出，还要访问中间], [`deque`], [按下标访问和两端操作都快；内存不连续],
  [已经拿到位置，要插入、删除或搬移结点], [`list`], [只有不需要重新查找位置时才有优势],
  [回到上一步 / 按层搜索], [`stack` / `queue`], [前者后进先出，后者先进先出],
  [反复取最大值或最小值，不关心其他元素的顺序], [`priority_queue`], [能直接读堆顶，插入和弹出都是 $O(log n)$],
  [边插入、删除，边求前驱或后继], [`set` / `multiset`], [相同的值要保留多份时用后者],
  [按键存值，还要按键的顺序遍历], [`map` / `multimap`], [每个键只对应一个值时用前者，要保留多条记录时用后者],
  [只判断有没有、按键计数], [`unordered_set` / `unordered_map`], [平均 $O(1)$；值的范围小而且密集时，直接用下标数组更简单],
  [处理文本 / 处理一整排 0 和 1], [`string` / `bitset`], [前者按字节处理；后者可以移位和按位合并],
)
