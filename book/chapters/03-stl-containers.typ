#import "../theme/theme.typ": *
#let api = ftable.with(columns: (2.35fr, 3fr, 1fr), header: ([调用], [结果与限制], [时间]))

= STL 容器手册 <sec:stl-containers>

== 迭代器：位置和边界 <sec:stl-iterators>

迭代器可以看成容器里的一个位置。`c.begin()` 指向第一个元素，`c.end()` 指向最后一个元素的下一个位置，那里没有元素。
STL 的区间都是左闭右开的 `[l, r)`，不含 `r`；`l == r` 时区间为空，所以空容器满足 `c.begin() == c.end()`。
本章下标从 0 开始，$n$ 是容器当前的元素个数；表中的复杂度假定复制或比较一个元素只需 $O(1)$。

#api(
  [`c.begin()`、`c.end()`], [正向遍历的起点和终点。`c.end()` 处没有元素，不能写 `*c.end()`], [$O(1)$],
  [`c.cbegin()`、`c.cend()`], [同上，但得到的是只读迭代器，不能通过它修改元素], [$O(1)$],
  [`c.rbegin()`、`c.rend()`], [倒序遍历的起点和终点，对它们做 `++` 会走向前一个元素。哈希表没有这两个成员], [$O(1)$],
  [`c.size()`、`c.empty()`], [元素个数、是否为空。`size()` 是无符号数，容器为空时 `c.size() - 1` 会变成一个很大的数], [$O(1)$],
  [`next(it, k)`、`prev(it, k)`], [返回向后或向前移动 `k` 步后的位置，`it` 本身不变。哈希表的迭代器不能向前移动], [见下文],
  [`advance(it, k)`], [把 `it` 本身移动 `k` 步。移动时不能越过开头或末尾], [见下文],
  [`distance(l, r)`], [从 `l` 走到 `r` 要几步。除随机访问容器外，`r` 必须在 `l` 后面], [见下文],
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
再按函数列出参数和返回值。表中 `T` 是元素类型（`vector<int>` 里的 `int`），`it`、`l`、`r` 是迭代器，`k` 是个数。

#code-file("/code/stl-containers/vector-usage.cpp", title: "vector 的常用写法")

#api(
  [`vector<T> v;`\ `vector<T> v(k);`\ `vector<T> v(k, x);`\ `vector<T> v = {a, b, c};`\ `vector<T> v(l, r);`], [空数组；`k` 个默认值（整数为 0）；`k` 个 `x`；列出的元素；复制迭代器区间 `[l, r)`], [$O(k)$],
  [`T& v[i]`\ `T& v.at(i)`], [下标为 `i` 的元素，可以读也可以赋值。下标必须在 `[0, v.size())` 内；`at` 越界时抛出异常，`[]` 不检查], [$O(1)$],
  [`T& v.front()`\ `T& v.back()`\ `T* v.data()`], [第一个、最后一个元素，数组不能为空；`data()` 返回指向第一个元素的指针], [$O(1)$],
  [`size_t v.size()`\ `bool v.empty()`], [元素个数、是否为空。`size()` 是无符号数，参与减法前先转成 `int`：写 `sz(v)`], [$O(1)$],
  [`void v.push_back(x)`\ `T& v.emplace_back(args...)`], [在末尾添加 `x`；`emplace_back` 用参数直接构造，例如 `vector<pii> e; e.emplace_back(1, 2);`。空间不够时会整体搬到更大的空间], [均摊 $O(1)$],
  [`void v.pop_back()`], [删除最后一个元素，不返回它的值；数组不能为空。要用这个值，先读 `v.back()` 再删], [$O(1)$],
  [`iterator v.insert(it, x)`\ `iterator v.insert(it, k, x)`], [在 `it` 前插入一个 `x`，或 `k` 个 `x`；返回第一个新元素的位置。`v.insert(v.begin(), x)` 插到开头], [$O(n)$],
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

#api(
  [`a[i]`、`a.at(i)`、`a.data()`], [按下标读写；`at` 会检查下标；`data()` 返回指向第一个元素的指针], [$O(1)$],
  [`a.front()`、`a.back()`、`a.size()`], [第一个、最后一个元素；`size()` 总是等于尖括号里写的长度], [$O(1)$],
  [`a.fill(x)`、`a.swap(b)`], [把所有元素设为 `x`；与同样长度的数组逐个交换元素。交换后原来的迭代器仍指向原来的位置], [$O(n)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/array-api.cpp", title: "统计只含数字的字符串")
]

=== deque：两端都要增删，还要按下标访问

`deque<int> q;` 在队首、队尾添加和删除元素，以及按下标访问，都是 $O(1)$。它分成若干段存储，所以不能把第一个元素的地址当成一整段数组来用。

#api(
  [`q.push_front(x)`、`q.push_back(x)`], [在队首或队尾添加元素], [$O(1)$],
  [`q.pop_front()`、`q.pop_back()`], [删除队首或队尾元素，不返回它的值；队列不能为空], [$O(1)$],
  [`q.front()`、`q.back()`、`q[i]`], [队首、队尾、下标为 `i` 的元素；访问的位置必须存在], [$O(1)$],
  [`q.insert(it, x)`、`q.erase(it)`], [在 `it` 前插入，或删除 `it` 处的元素。在中间操作要移动其他元素], [$O(n)$],
  [`q.resize(k)`、`q.clear()`], [把长度改为 `k`（新增的整数为 0）；清空], [$O(n+k)$、$O(n)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/deque-api.cpp", title: "紧急任务排到队首")
]
#warn[在两端添加元素后，所有迭代器失效，但指向原有元素的引用仍然有效。删除队首元素时，只有被删的元素失效；
删除队尾元素时，原来的 `end()` 也会失效。在中间插入或删除后，迭代器和引用都要重新获取。]

=== list：已知位置时插入、删除和搬移

`list<int> a;` 是双向链表，不能写 `a[i]`。已经拿到位置时，插入和删除都是 $O(1)$；但要找到第 $k$ 个元素，得从头走 $k$ 步。
插入和搬移不会让其他结点的迭代器失效，删除只让被删的结点失效。

#api(
  [`a.front()`、`a.back()`], [第一个、最后一个元素；链表不能为空], [$O(1)$],
  [`a.push_front(x)`、`a.push_back(x)`、`a.pop_front()`、`a.pop_back()`], [在两端添加或删除元素；删除前先确认链表不空], [$O(1)$],
  [`a.insert(it, x)`、`a.erase(it)`], [在 `it` 前插入，返回新结点的位置；删除 `it` 处的结点，返回它后面的位置], [$O(1)$],
  [`a.splice(it, b, p)`、`a.splice(it, b)`], [把链表 `b` 中位置 `p` 的结点，或 `b` 的全部结点，搬到 `a` 的 `it` 前面。结点不复制，搬走后不再属于 `b`], [$O(1)$],
  [`a.sort()`、`a.reverse()`], [稳定的升序排序；原地反转。通用的 `sort` 要求随机访问，不能用于链表], [$O(n log n)$、$O(n)$],
  [`a.unique()`、`a.remove(x)`], [相邻的相同值只留第一个；删除所有等于 `x` 的元素。C++20 起两者都返回删除的个数], [$O(n)$],
  [`a.merge(b)`], [把长度为 $m$ 的 `b` 合并进 `a`，之后 `b` 为空。合并前两条链表都必须已经升序], [$O(n+m)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/list-api.cpp", title: "把一项任务从待办移到已完成")
]

#pagebreak(weak: true)
== string：字符、子串和查找 <sec:stl-string>

`string s(n, 'a');` 建立由 $n$ 个 `a` 组成的字符串。`string` 按字节存储：英文字母和数字各占一个位置，一个 UTF-8 汉字占三个位置。
下表中 `p` 是起始下标，`k` 是长度（不是右端点），`t` 的长度是 $m$。省略查找起点时，`s.find(t)` 从头往后找，`s.rfind(t)` 从尾往前找。

#api(
  [`s.size()`、`s.length()`、`s.empty()`], [前两个都返回字节数，不含末尾的 `\0`；`empty()` 判断是否为空], [$O(1)$],
  [`s[i]`、`s.at(i)`、`s.front()`、`s.back()`], [读写已有的字符；`at` 越界时抛出异常；取首尾字符时串不能为空], [$O(1)$],
  [`s.c_str()`、`s.data()`], [返回指向字符的指针，末尾有 `\0`。串中间也可能有 `\0`，这时 C 风格的字符串函数会提前停止], [$O(1)$],
  [`s.swap(t)`、`s.erase(p)`], [交换两个字符串；从下标 `p` 一直删到末尾，`p` 可以等于长度], [$O(1)$、$O(n)$],
  [`s.push_back(c)`、`s.pop_back()`], [在末尾添加一个字符；删除最后一个字符，删除前串不能为空], [均摊 $O(1)$],
  [`s += t`、`s.append(t)`、`s + t`], [前两种把 `t` 接到 `s` 后面；`s + t` 生成一个新串，`s` 不变], [$O(n+m)$],
  [`s.assign(k, c)`、`s.resize(k, c)`、`s.clear()`], [把整个串换成 `k` 个 `c`；把长度改为 `k`，不够的补 `c`；清空], [$O(n+k)$],
  [`s.reserve(k)`、`s.capacity()`], [预留空间，长度不变；查看已分配的空间], [$O(n)$、$O(1)$],
  [`s.substr(p, k)`、`s.substr(p)`], [复制从 `p` 开始最多 `k` 个字符；省略 `k` 时取到末尾。`p` 等于长度时得到空串，`p` 大于长度时抛出异常], [与复制的长度成正比],
  [`s.insert(p, t)`、`s.erase(p, k)`、`s.replace(p, k, t)`], [在 `p` 前插入 `t`；从 `p` 开始删除最多 `k` 个字符；把这些字符替换成 `t`。`p` 可以等于长度], [$O(n+m)$],
  [`s.find(t, p)`、`s.rfind(t, p)`], [返回匹配的起点。`find` 找起点 $>= p$ 的第一个匹配，`rfind` 找起点 $<= p$ 的最后一个匹配], [$O(n m)$],
  [`s.find(c)`、`s.rfind(c)`], [字符 `c` 第一次、最后一次出现的下标。所有查找函数找不到时都返回 `string::npos`], [$O(n)$],
  [`s.find_first_of(t)`、`s.find_last_of(t)`], [找第一个或最后一个出现在 `t` 中的字符。`t` 是一组字符，不是要找的子串], [$O(n m)$],
  [`s.find_first_not_of(t)`、`s.find_last_not_of(t)`], [找第一个或最后一个不在 `t` 中的字符], [$O(n m)$],
  [`s.compare(t)`、`s.starts_with(t)`、`s.ends_with(t)`], [按字典序比较，结果为负、零、正分别表示小于、等于、大于；后两个（C++20）判断 `t` 是否为前缀、后缀], [$O(m)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/string-api.cpp", title: "在分隔符处拆成两段")
]
#usage[`splitField("x=a=b")` 得到 `{"x", "a=b"}`。查找的结果要用 `auto` 或 `size_t` 保存，并先确认它不是 `npos` 再加 1，
否则 `npos + 1` 会变成 0。`s[i] = c` 只修改一个字符，不会让迭代器和引用失效；插入、删除或替换子串之后，要重新获取位置和指针。]

== stack、queue 和 priority_queue <sec:stl-adaptors>

`stack<int> s;` 是后进先出的栈，`queue<int> q;` 是先进先出的队列。两者内部默认用 `deque` 存储，只提供压入、弹出和查看两端的操作，
不能遍历。如果需要查看中间的元素，就直接用 `deque`。

#api(
  [`s.push(x)`、`s.emplace(x)`、`s.top()`、`s.pop()`], [压入栈顶、在栈顶直接构造、读栈顶、弹出栈顶；`pop()` 不返回值], [$O(1)$],
  [`q.push(x)`、`q.emplace(x)`、`q.pop()`], [在队尾入队、在队尾直接构造、队首出队；`pop()` 不返回值], [$O(1)$],
  [`q.front()`、`q.back()`], [最早入队和最晚入队的元素], [$O(1)$],
  [`s.size()`、`q.size()`、`s.empty()`、`q.empty()`], [元素个数、是否为空。读栈顶、读队首队尾和弹出之前，都要确认不为空], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/adaptors-api.cpp", title: "用栈和队列比较正序与倒序")
]

需要反复取出最大值或最小值时，用堆。`priority_queue<int> h;` 是大根堆，堆顶是最大值；小根堆要写成
`priority_queue<int, vector<int>, greater<int>> h;`。自定义比较器 `cmp(a, b)` 返回 `true` 表示 `a` 比 `b` 晚出堆，
必须用 `<` 或 `>` 这样的严格比较，不能用 `>=`。

#api(
  [`h.push(x)`、`h.emplace(x)`], [插入一个元素。堆只保证堆顶是最值，其余元素并没有排好序], [均摊 $O(log n)$],
  [`h.top()`、`h.pop()`], [读堆顶、删除堆顶，堆不能为空。还要用堆顶的值，就先复制下来再弹出], [$O(1)$、$O(log n)$],
  [`h.empty()`、`h.size()`], [是否为空、元素个数。堆不能按值查找，也不能删除堆顶以外的元素], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/heap-api.cpp", title: "自定义出堆顺序：代价小的先出，代价相同时编号小的先出")
]
#usage[执行 `JobQueue h; h.push({4, 7}); h.push({4, 2});` 后，`h.top().id` 是 2。`top()` 返回的是引用，
下一次插入或弹出之后，这个引用就可能失效，所以后面还要用的值应先复制下来。]

== set 和 multiset：有序的键 <sec:stl-set>

`set<int> s;` 中每个值只保留一份；`multiset<int>` 允许重复。两者都按从小到大的顺序遍历，适合在不断插入、删除的同时求前驱、后继和最小值。
元素不能直接修改，要先删除再插入新值。需要求排名或第 $k$ 小时，用 @tpl:pbds 的排名树。下表中 $k$ 是找到或删除的元素个数。

#api(
  [`s.insert(x)`、`s.emplace(x)`], [`set` 返回一个 `pair`：新元素（或已有的同值元素）的位置，以及是否真的插入了；`multiset` 总会插入，只返回位置], [$O(log n)$],
  [`s.find(x)`、`s.contains(x)`], [`find` 返回某个等于 `x` 的元素的位置，找不到时返回 `end()`；`contains`（C++20）只判断有没有], [$O(log n)$],
  [`s.count(x)`], [`x` 出现的次数。对 `set` 来说只会是 0 或 1], [$O(log n+k)$],
  [`s.lower_bound(x)`、`s.upper_bound(x)`], [第一个 $>= x$ 的位置、第一个 $> x$ 的位置；不存在时返回 `end()`], [$O(log n)$],
  [`s.equal_range(x)`], [同时返回上面两个位置组成的 `pair`；两者相等说明没有 `x`], [$O(log n)$],
  [`s.erase(x)`、`s.erase(it)`], [按值删除时删掉所有等于 `x` 的元素，返回删除的个数；按位置删除时只删这一个，返回它后面的位置], [$O(log n+k)$、均摊 $O(1)$],
  [`s.erase(l, r)`、`s.clear()`], [删除迭代器区间 `[l, r)` 内的元素；清空], [$O(log n+k)$、$O(n)$],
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

#api(
  [`mp[k]`、`mp.at(k)`], [键 `k` 存在时，两者都返回对应值的引用。键不存在时，`mp[k]` 会插入这个键并把值设为默认值（整数为 0），`at` 则抛出异常。`multimap` 没有这两个操作], [$O(log n)$],
  [`mp.insert({k, v})`、`mp.emplace(k, v)`], [键已存在时不覆盖原来的值；返回 `{位置, 是否插入}`。`multimap` 总会插入，只返回位置], [$O(log n)$],
  [`mp.try_emplace(k, v)`、`mp.insert_or_assign(k, v)`], [键不存在时都会插入。键已存在时，`try_emplace` 什么也不做，`insert_or_assign` 用 `v` 覆盖原来的值], [$O(log n)$],
  [`mp.find(k)`、`mp.contains(k)`、`mp.count(k)`], [分别返回键的位置、是否存在、出现次数；找不到时分别得到 `end()`、`false`、0], [$O(log n)$，计数再加上次数],
  [`mp.lower_bound(k)`、`mp.upper_bound(k)`、`mm.equal_range(k)`], [按键求下界、上界，或同时求两者。从下界遍历到上界，就能取出同一个键的所有记录], [$O(log n)$],
  [`mp.erase(k)`、`mp.erase(it)`、`mm.erase(l, r)`], [按键删除时删掉这个键的所有记录，返回删除的个数；按位置或区间删除时，返回被删部分后面的位置], [按键删除 $O(log n)$ 再加删除个数；按位置均摊 $O(1)$],
  [`mp.clear()`、`mm.clear()`], [清空], [$O(n)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/map-api.cpp", title: "统计每个键出现的次数，并记下出现的下标")
]
#usage[`indexKeys({4, 1, 4})` 中键 4 的计数是 2；在 `multimap` 里，键 4 的两条记录依次是下标 0 和 2。同一个键的多条记录按插入的先后排列。]

== unordered_map 和 unordered_set：只按键查找 <tpl:chash>

`unordered_map` 存键值对，`unordered_set` 只存键。它们根据键的哈希值把元素分到不同的桶里，遍历顺序不确定，也不能求前驱和后继。
下表以整数键为准：每次按键操作平均 $O(1)$，最坏 $O(n)$。

#api(
  [`mp[k]`、`mp.at(k)`], [键不存在时，`mp[k]` 会插入这个键并设为默认值；`at` 不插入，而是抛出异常], [平均 $O(1)$，最坏 $O(n)$],
  [`mp.emplace(k, v)`、`s.insert(k)`], [只在键不存在时插入，返回 `{位置, 是否插入}`], [平均 $O(1)$，最坏 $O(n)$],
  [`mp.find(k)`、`s.contains(k)`、`s.count(k)`], [返回位置（找不到时为 `end()`）、是否存在、出现次数（0 或 1）。两种容器都有这三个成员], [平均 $O(1)$，最坏 $O(n)$],
  [`mp.erase(k)`、`s.erase(it)`], [按键删除，返回删除的个数；按位置删除，返回下一个位置], [平均 $O(1)$，最坏 $O(n)$],
  [`mp.max_load_factor(f)`、`mp.reserve(k)`], [设置每个桶平均最多放几个元素；按预计的元素个数 `k` 提前分好桶，避免插入过程中反复重新分桶。重新分桶后旧的迭代器失效，引用仍然有效], [$O(1)$；重新分桶平均 $O(n)$],
  [`mp.clear()`、`s.clear()`], [清空], [$O(n)$],
)

如果很多键落进同一个桶，查找一个键就要在这个桶里逐个比较。整数的默认哈希值就是它本身，桶数的取法也是固定的，
所以出题人或 Codeforces 上的 hack 者可以专门构造一批落进同一个桶的键，让连续插入退化成 $O(n^2)$。下面的模板先给键加上
一个每次运行都不同的随机种子，再把各位打乱，这样别人就没法事先构造出冲突的键。它只能防住专门构造的数据，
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

#api(
  [`make_pair(x, y)`、`p.first`、`p.second`], [建立一个 `pair`；按名字读写第一项、第二项], [$O(1)$],
  [`make_tuple(x, y, z)`、`get<1>(t)`], [建立一个三元的 `tuple`；取下标为 1 的项（即第二项），下标必须是常数，取出的项可以赋值], [$O(1)$],
  [`tie(x, y) = p`、`tie(x, ignore, z) = t`], [把各项分别存进已有的变量，`ignore` 表示跳过这一项。要新建变量，写 `auto [a, b] = p;`], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/tuple-api.cpp", title: "按多个字段的字典序取最小记录")
]

=== bitset：一次处理一整排 0 和 1

`bitset<N> b;` 的每一位初始都是 0，`N` 必须是编译时就确定的常数。最右边一位的下标是 0。用一位表示一个状态时，
一次按位或运算就能合并一整排状态。下表中 $B = ceil(N \/ 64)$，即这个 `bitset` 占用的 64 位整数的个数。

#api(
  [`b[i]`、`b.test(i)`、`b.set(i)`、`b.reset(i)`、`b.flip(i)`], [读写第 `i` 位、读第 `i` 位、设为 1、设为 0、取反。下标必须小于 `N`；除 `[]` 外，这些成员越界时会抛出异常], [$O(1)$],
  [`b.set()`、`b.reset()`、`b.flip()`], [所有位设为 1、设为 0、取反], [$O(B)$],
  [`b.count()`、`b.any()`、`b.none()`、`(b.all)()`], [1 的个数；是否有 1；是否全为 0；是否全为 1。主模板定义了宏 `all(x)`，直接写 `b.all()` 会被当成宏展开而编译失败，所以要加括号写成 `(b.all)()`，或者写 `b.count() == N`], [$O(B)$],
  [`b & c`、`b | c`、`b ^ c`、`~b`], [按位与、或、异或、取反；也可以写成 `b |= c` 这样的复合赋值], [$O(B)$],
  [`b << k`、`b >> k`], [向高位或低位移动 `k` 位，空出的位补 0，移出范围的位丢弃。`k` 不小于 `N` 时结果全为 0], [$O(B)$],
  [`b.to_string()`、`b.to_ullong()`], [转成字符串，高位在前；转成无符号整数，装不下时抛出异常], [$O(N)$、$O(B)$],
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
