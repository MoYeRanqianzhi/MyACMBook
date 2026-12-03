#import "../theme/theme.typ": *
#let api = ftable.with(columns: (2.35fr, 3fr, 1fr), header: ([调用], [结果与限制], [时间]))

= STL 容器手册 <sec:stl-containers>

== 迭代器：位置和边界 <sec:stl-iterators>

把迭代器想成一个位置。`c.begin()` 指向第一项，`c.end()` 指向最后一项的后一格。左闭右开区间 `[l, r)` 不含 `r`；`l == r` 时区间为空，空容器满足 `c.begin() == c.end()`。本章下标从 0 开始，$n$ 是当前元素个数；复杂度按复制、比较一个元素耗时 $O(1)$ 计算。

#api(
  [`c.begin()`、`c.end()`], [正向遍历的起点和终点。不要读 `*c.end()`], [$O(1)$],
  [`c.cbegin()`、`c.cend()`], [取得只读迭代器，不通过它修改元素], [$O(1)$],
  [`c.rbegin()`、`c.rend()`], [逆向遍历的起点和终点，`++` 向前一项走；哈希表没有这组成员], [$O(1)$],
  [`c.size()`、`c.empty()`], [元素个数、是否为空。`size()` 无符号，空时减 1 会绕回大数], [$O(1)$],
  [`next(it, k)`、`prev(it, k)`], [返回移动后的位置，`it` 不变；后退需要双向迭代器], [见下文],
  [`advance(it, k)`], [移动 `it` 本身。不要越过首尾边界], [见下文],
  [`distance(l, r)`], [从 `l` 到 `r` 要走几步。非随机访问时，`r` 必须能从 `l` 向前走到], [见下文],
)

`vector`、`array`、`deque` 和 `string` 支持随机访问：移动 $k$ 步、两位置相减都是 $O(1)$。链表和有序集合要一步步走，耗时与步数成正比；哈希表只能向前走。要求两处相距几步，两个迭代器必须来自同一容器。

#block(breakable: false)[
#code-file("/code/stl-containers/iterator-api.cpp", title: "倒着取最后 k 项（k 非负）")
]
#usage[`lastFirst({2, 5, 8}, 2)` 得到 `{8, 5}`。正向遍历写 `for (auto it = c.begin(); it != c.end(); ++it)`，能读元素时才进循环。]

#pagebreak(weak: true)
== 顺序容器：vector、array、deque 和 list <sec:stl-sequence>

=== vector：默认用的动态数组

元素连续存放，按下标访问只需 $O(1)$，在末尾添加均摊 $O(1)$。`vector<int> v(n, x);` 建立 $n$ 个 `x`；只写 `vector<int> v(n);` 时各项为 0。

#api(
  [`v[i]`、`v.at(i)`], [读写第 `i` 项；下标须在范围内，后者越界会抛异常], [$O(1)$],
  [`v.front()`、`v.back()`、`v.data()`], [前两者取非空数组的首尾；后者取连续存储的指针（普通元素类型）], [$O(1)$],
  [`v.push_back(x)`、`v.emplace_back(x)`], [在尾部复制或就地构造一项；扩容时要搬走原有元素], [均摊 $O(1)$],
  [`v.pop_back()`], [删末项，无返回值，数组不能为空], [$O(1)$],
  [`v.insert(it, x)`、`v.erase(it)`、`v.erase(l, r)`], [在 `it` 前插入，或删一项、一段。返回新项或被删部分的后继，可能是 `end()`], [$O(n)$],
  [`v.reserve(k)`、`v.capacity()`], [预留至少 `k` 项的空间，不改变长度；后者返回容量], [$O(n)$、$O(1)$],
  [`v.resize(k, x)`、`v.assign(k, x)`], [前者保留前缀，多出的位置补 `x`；后者把整段换成 `k` 个 `x`], [$O(n+k)$],
  [`v.clear()`、`v.swap(w)`], [清空但保留容量；或与另一数组交换内容], [$O(n)$、$O(1)$],
)

#block(breakable: false)[
#code-file("/code/stl-containers/vector-api.cpp", title: "删除一段并取后继（0 ≤ i ≤ 长度，k 非负）")
]
#warn[扩容会使全部迭代器、指针和引用失效。没有扩容时，插入点或删除点及其后的位置也不能再用，包括旧 `end()`。遍历中删除时用 `it = v.erase(it)` 接着走，不要再自增一次。]

=== array：长度在编译时就知道

`array<int, 4> a{};` 建立四个 0，不会扩容。适合固定大小的坐标和计数表，可整体复制、按字典序比较。只写 `array<int, 4> a;` 时，局部数组里的整数没有初值。

#api(
  [`a[i]`、`a.at(i)`、`a.data()`], [按下标读写、检查下标后读写、取数组首地址], [$O(1)$],
  [`a.front()`、`a.back()`、`a.size()`], [取首尾须非空；长度始终是模板参数给出的值], [$O(1)$],
  [`a.fill(x)`、`a.swap(b)`], [全部填成 `x`；与等长数组逐项交换。原位置仍有效], [$O(n)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/array-api.cpp", title: "统计只含数字的字符串")
]

=== deque：两端都要增删，还要按下标取数

`deque<int> q;` 的首尾增删和下标访问都是 $O(1)$。它分段存储，不能把它的首地址当成一整段数组使用。

#api(
  [`q.push_front(x)`、`q.push_back(x)`], [从队首或队尾插入], [$O(1)$],
  [`q.pop_front()`、`q.pop_back()`], [从队首或队尾删除，不返回元素；须非空], [$O(1)$],
  [`q.front()`、`q.back()`、`q[i]`], [取首、尾或下标为 `i` 的元素；位置须存在], [$O(1)$],
  [`q.insert(it, x)`、`q.erase(it)`], [在 `it` 前插入或删除 `it` 指向的项；中间操作会搬动元素], [$O(n)$],
  [`q.resize(k)`、`q.clear()`], [改为长度 `k`（新增整数补 0），或清空], [$O(n+k)$、$O(n)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/deque-api.cpp", title: "紧急任务排到队首")
]
#warn[两端插入后迭代器失效，但原元素的引用仍有效。只删首项且队列还有元素时，仅被删项失效；删尾项还会使旧 `end()` 失效。中间插删后迭代器和引用都要重取。]

=== list：手里已有位置，要搬走整个结点

`list<int> a;` 是双向链表，不支持 `a[i]`。已知位置时插删只需 $O(1)$，但找第 $k$ 项得走 $k$ 步。插入和搬移不使原结点的位置失效，删除只使被删结点失效。

#api(
  [`a.front()`、`a.back()`], [取首尾元素，链表不能为空], [$O(1)$],
  [`a.push_front(x)`、`a.push_back(x)`、`a.pop_front()`、`a.pop_back()`], [两端各可插入、删除；弹出前先判空], [$O(1)$],
  [`a.insert(it, x)`、`a.erase(it)`], [在 `it` 前插入并返回新位置；删除则返回后继], [$O(1)$],
  [`a.splice(it, b, p)`、`a.splice(it, b)`], [把另一链表 `b` 中的结点 `p` 或整条链搬到 `it` 前，移动的结点不再属于 `b`], [$O(1)$],
  [`a.sort()`、`a.reverse()`], [稳定升序排序；原地反转。通用 `sort` 需要随机访问，不能用在链表上], [$O(n log n)$、$O(n)$],
  [`a.unique()`、`a.remove(x)`], [只保留连续相同值中的第一项；删除所有 `x`。两者在 C++20 中都返回删除数], [$O(n)$],
  [`a.merge(b)`], [把长为 $m$ 的 `b` 并入 `a`，`b` 变空。两条链都须已升序], [$O(n+m)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/list-api.cpp", title: "把一项从待办移到已完成")
]

#pagebreak(weak: true)
== string：字符、子串和查找 <sec:stl-string>

`string s(n, 'a');` 建立 $n$ 个 `a`。它按字节存储；ASCII 英文一个字母占一个位置，UTF-8 汉字不是如此。下表 `p` 是起始下标，`k` 是长度而不是右端点，`t` 长 $m$，截取的子串长 $h$。省略查找起点时，`s.find(t)` 从头向后找，`s.rfind(t)` 从尾向前找。

#api(
  [`s.size()`、`s.length()`、`s.empty()`], [前两项返回字节数，不含末尾终止符；第三项判空], [$O(1)$],
  [`s[i]`、`s.at(i)`、`s.front()`、`s.back()`], [读写已有字符；`at` 越界抛异常，首尾须非空], [$O(1)$],
  [`s.c_str()`、`s.data()`], [返回连续字节的指针，尾部有 `\0`；串中也可能含 `\0`，C 字符串函数会提前停], [$O(1)$],
  [`s.swap(t)`、`s.erase(p)`], [交换两个字符串；或从 `p` 删到末尾，`p` 可等于长度], [$O(1)$、$O(n)$],
  [`s.push_back(c)`、`s.pop_back()`], [末尾加一字符、删除末字符，删除前须非空], [均摊 $O(1)$],
  [`s += t`、`s.append(t)`、`s + t`], [前两种改原串（扩容会复制）；最后一种构造新串], [$O(n+m)$],
  [`s.assign(k, c)`、`s.resize(k, c)`、`s.clear()`], [分别是全部换成 `k` 个 `c`、保留前缀并用 `c` 补长、清空], [$O(n+k)$],
  [`s.reserve(k)`、`s.capacity()`], [预留容量，不改变长度；或查看容量], [$O(n)$、$O(1)$],
  [`s.substr(p, k)`、`s.substr(p)`], [复制从 `p` 起至多 `k` 个字符，省略 `k` 就取到末尾。`p == n` 得空串，`p > n` 抛异常], [$O(h+1)$],
  [`s.insert(p, t)`、`s.erase(p, k)`、`s.replace(p, k, t)`], [在 `p` 前插入、从 `p` 起删除或替换至多 `k` 个字符；`p` 可等于长度], [$O(n+m)$],
  [`s.find(t, p)`、`s.rfind(t, p)`], [返回匹配起点；前者取第一个起点 $>= p$ 的匹配，后者取最后一个起点 $<= p$ 的匹配], [$O(n m+n+1)$],
  [`s.find(c)`、`s.rfind(c)`], [首个或最后一个字符 `c` 的下标；所有查找都用 `string::npos` 表示找不到], [$O(n)$],
  [`s.find_first_of(t)`、`s.find_last_of(t)`], [找首个或最后一个属于字符集 `t` 的字符，不是找子串], [$O(n(m+1))$],
  [`s.find_first_not_of(t)`、`s.find_last_not_of(t)`], [找首个或最后一个不属于 `t` 的字符], [$O(n(m+1))$],
  [`s.compare(t)`、`s.starts_with(t)`、`s.ends_with(t)`], [按字典序比较（只看正负或零）；后两者判断前后缀], [$O(m+1)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/string-api.cpp", title: "在分隔符处切成两段")
]
#usage[`splitField("x=a=b")` 得到 `{"x", "a=b"}`。用 `auto` 保存查找结果；确认不是 `npos` 再加 1，否则会绕回 0。`s[i] = c` 只改字符，不使迭代器或引用失效。插入、删除、替换子串后应重新取位置和指针。]

== stack、queue 和 priority_queue <sec:stl-adaptors>

`stack<int> s;` 后进先出，`queue<int> q;` 先进先出。两者默认用 `deque` 存元素，只开放首尾的指定操作，不能遍历。要边走边看内部元素就直接用 `deque`。

#api(
  [`s.push(x)`、`s.emplace(x)`、`s.top()`、`s.pop()`], [在栈顶压入、就地构造、取值、弹出；弹出不返回值], [$O(1)$],
  [`q.push(x)`、`q.emplace(x)`、`q.pop()`], [队尾入队、队尾就地构造、队首出队；出队不返回值], [$O(1)$],
  [`q.front()`、`q.back()`], [分别取最早和最晚入队的元素], [$O(1)$],
  [`s.size()`、`q.size()`、`s.empty()`、`q.empty()`], [查看元素个数或判空；取顶、取首尾、弹出都要求非空], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/adaptors-api.cpp", title: "用栈和队列比较正序与倒序")
]

每次只取最值时用堆。`priority_queue<int> h;` 是大根堆；小根堆写 `priority_queue<int, vector<int>, greater<int>> h;`。比较器返回 `true` 表示左项的优先级比右项低，不能用 `>=`。

#api(
  [`h.push(x)`、`h.emplace(x)`], [插入元素并恢复堆序，不保证其余元素全都排好序], [均摊 $O(log n)$],
  [`h.top()`、`h.pop()`], [读堆顶、删堆顶；都要求非空。要留值先复制，再弹出], [$O(1)$、$O(log n)$],
  [`h.empty()`、`h.size()`], [判空、取个数。没有按值查找或删除的成员], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/heap-api.cpp", title: "自定义堆顶：代价小、编号小的先出")
]
#usage[`JobQueue h; h.push({4, 7}); h.push({4, 2});` 此时 `h.top().id` 是 2。还要用这个堆顶值，就在下一次插入或弹出前把它复制下来。]

== set 和 multiset：有序的键 <sec:stl-set>

`set<int> s;` 只保留不同的键；换成 `multiset<int>` 就允许重复。两者默认都按从小到大的顺序遍历，适合动态求前驱、后继和最小值。键不能就地改，须先删后插。想查排名或第 $k$ 小，用 @tpl:pbds 的排名树。下表 $k$ 是命中或删除的个数。

#api(
  [`s.insert(x)`、`s.emplace(x)`], [`set` 返回位置和是否插入成功组成的 `pair`；`multiset` 直接返回新位置], [$O(log n)$],
  [`s.find(x)`、`s.contains(x)`], [返回任一匹配位置，找不到是 `end()`；后者只回答有无], [$O(log n)$],
  [`s.count(x)`], [返回出现次数。`set` 的结果至多为 1], [$O(log n+k)$],
  [`s.lower_bound(x)`、`s.upper_bound(x)`], [分别找首个 $>= x$ 和首个 $> x$ 的位置；没有就是 `end()`], [$O(log n)$],
  [`s.equal_range(x)`], [返回上述两个边界组成的 `pair`；相等说明没有 `x`], [$O(log n)$],
  [`s.erase(x)`、`s.erase(it)`], [按值删全部并返回个数；按有效位置只删一份并返回后继], [$O(log n+k)$、均摊 $O(1)$],
  [`s.erase(l, r)`、`s.clear()`], [删迭代器区间或清空], [$O(log n+k)$、$O(n)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/set-api.cpp", title: "找前驱并拿走一份")
]
#warn[`s.erase(s.find(x))` 只能在 `x` 存在时用，不能删 `end()`。`set`、`multiset`、`map`、`multimap` 插入不使原迭代器失效，删除只使被删项失效。在有序树上找下界要用成员函数；通用二分可能要移动迭代器 $O(n)$ 次。]

== map 和 multimap：有序的键值对 <sec:stl-map>

`map<int, int> mp;` 给每个键配一个值；`multimap<int, int> mm;` 可在同一键下存多条记录。迭代器 `it` 指向键值对：`it->first` 是只读键，`it->second` 是可改的值。两种字典都按键排序。

#api(
  [`mp[k]`、`mp.at(k)`], [已有键时两者都返回值的引用；缺键时前者插入默认值（整数为 0），后者抛异常。`multimap` 没有这两项], [$O(log n)$],
  [`mp.insert({k, v})`、`mp.emplace(k, v)`], [已有键则不覆盖；返回 `{位置, 是否插入}`。可重字典总插入并只返回位置], [$O(log n)$],
  [`mp.try_emplace(k, v)`、`mp.insert_or_assign(k, v)`], [缺键都插入；有键时前者不构造新值，后者覆盖旧值], [$O(log n)$],
  [`mp.find(k)`、`mp.contains(k)`、`mp.count(k)`], [查位置、查有无、查个数。找不到分别返回 `end()`、`false`、0], [$O(log n)$，计数另加命中数],
  [`mp.lower_bound(k)`、`mp.upper_bound(k)`、`mm.equal_range(k)`], [按键找下界、上界或两个边界；遍历这段可以读出全部同键记录], [$O(log n)$],
  [`mp.erase(k)`、`mp.erase(it)`、`mm.erase(l, r)`], [按键删全部并返回个数；按位置或区间删除返回后继], [$O(log n+k_0)$、均摊 $O(1)$、$O(log n+k_0)$；$k_0$ 为删除数],
  [`mp.clear()`、`mm.clear()`], [清空字典], [$O(n)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/map-api.cpp", title: "统计每个键的次数，记录出现的下标")
]
#usage[`indexKeys({4, 1, 4})` 中键 4 的计数是 2，可重字典中同键两条记录的下标依次为 0、2（等价键保留插入顺序）。]

== unordered_map 和 unordered_set：只按键查 <tpl:chash>

`unordered_map` 存键值对，`unordered_set` 只存键。它们按哈希值分桶，不保证遍历顺序，也不能找前驱。下表按整数键计，单次按键操作平均 $O(1)$，最坏 $O(n)$。

#api(
  [`mp[k]`、`mp.at(k)`], [下标会在缺键时插入默认值；`at` 不插入，缺键时抛异常], [平均 $O(1)$，最坏 $O(n)$],
  [`mp.emplace(k, v)`、`s.insert(k)`], [只在键不存在时插入，返回 `{位置, 是否插入}`], [平均 $O(1)$，最坏 $O(n)$],
  [`mp.find(k)`、`s.contains(k)`、`s.count(k)`], [找位置或 `end()`、判断有无、返回 0 或 1；两种容器都可用], [平均 $O(1)$，最坏 $O(n)$],
  [`mp.erase(k)`、`s.erase(it)`], [按键返回删除个数；按有效位置删除返回后继], [平均 $O(1)$，最坏 $O(n)$],
  [`mp.max_load_factor(f)`、`mp.reserve(k)`], [先设正的最大负载因子，再按预期的元素个数 `k` 预留桶。重新分桶后旧迭代器失效，元素引用仍有效], [$O(1)$；重分桶平均 $O(n)$，最坏 $O(n^2)$],
  [`mp.clear()`、`s.clear()`], [清空表], [$O(n)$],
)

如果许多键都落进同一个桶，找一个键就得在桶里逐项比较。整数的默认哈希和常见实现的桶数可以预测；若测试数据专门挑选这些键，连续插入可能退化到平方时间。下面的模板先加本次运行的种子，再打散各位，使预先选好的键难以稳定碰到同一个桶。它不能保证每次查询都快。若题目要求最坏也只用对数时间，应选有序树。

#block(breakable: false)[
#code-file("/code/stl-containers/chash.cpp", prefix: "chash", title: "给整数键加上随机扰动")
]
#block(breakable: false)[
#code-file("/code/stl-containers/unordered-api.cpp", title: "记录每个数首次出现的下标")
]
#usage[`firstSeen({7, 4, 7})` 中键 7 对应 0。插入若触发重分桶，不要继续用旧迭代器；不重分桶时原位置仍有效。删除只使被删项失效。]

== pair、tuple 和 bitset <sec:stl-values>

=== pair 和 tuple：把几个字段作为一个值

两个字段用 `pair`，三个或更多用 `tuple`。它们默认按字典序比较，先比较第一项，相同才比较下一项。固定个数的整数字段构造、取值和比较都是 $O(1)$。

#api(
  [`make_pair(x, y)`、`p.first`、`p.second`], [建立二元组，或按名字读写其中一项], [$O(1)$],
  [`make_tuple(x, y, z)`、`get<1>(t)`], [建立三元组；按编译期下标取第二项，可赋值], [$O(1)$],
  [`tie(x, y) = p`、`tie(x, ignore, z) = t`], [用已有变量接收结果，`ignore` 跳过字段。`auto [a, b] = p;` 则新建变量], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/tuple-api.cpp", title: "多字段按字典序取小")
]

=== bitset：同时处理一排布尔值

`bitset<N> b;` 初始全为 0，`N` 必须在编译期确定。最右一位的下标是 0；一位表示一个状态时，按位或能同时合并一整排状态。下表按常见整字实现计，$W$ 是一个机器字的位数，$B = ceil(N/W)$。

#api(
  [`b[i]`、`b.test(i)`、`b.set(i)`、`b.reset(i)`、`b.flip(i)`], [读写、读、置一、清零、翻转一位。下标须小于 `N`；除 `[]` 外这些成员会检查越界], [$O(1)$],
  [`b.set()`、`b.reset()`、`b.flip()`], [整排置一、清零、取反], [$O(B)$],
  [`b.count()`、`b.any()`、`b.none()`、`(b.all)()`], [数 1，判断是否有 1、全 0、全 1。最后一项加括号以避开主模板的 `all` 宏], [$O(B)$],
  [`b & c`、`b | c`、`b ^ c`、`~b`], [逐位与、或、异或、取反；可用复合赋值写回], [$O(B)$],
  [`b << k`、`b >> k`], [向高位或低位移动，空位补 0，越界位丢弃。移动至少 `N` 位时结果全 0], [$O(B)$],
  [`b.to_string()`、`b.to_ullong()`], [输出高位在前的字符串；或转为无符号整数，值装不下会抛异常], [$O(N)$、$O(B)$],
)
#block(breakable: false)[
#code-file("/code/stl-containers/bitset-api.cpp", title: "用一次左移更新可达重量（重量非负）")
]
#usage[`reachable({2, 3})` 只有第 0、2、3、5 位是 1。若答案可能超过 63，须相应增加位数，而不是把重量对 64 取模。]

== 容器选择对照表 <sec:stl-choice>

#ftable(columns: (1.6fr, 1.4fr, 2.3fr), header: ([题目要做什么], [先选哪个], [判断依据]),
  [读取、排序、按下标反复访问], [`vector` / `array`], [长度随输入变就用前者，编译时已定可用后者],
  [两端都要进出，还要读中间], [`deque`], [下标和两端操作都快；不保证连续内存],
  [已拿到位置，要搬移结点], [`list`], [不用重新找位置才有优势],
  [回退到上一步 / 分层搜索], [`stack` / `queue`], [区分后进先出和先进先出],
  [反复取最值，不关心中间顺序], [`priority_queue`], [堆顶可直接取，插入和弹出只调整一条路径],
  [边插删边找前驱或后继], [`set` / `multiset`], [相同数要保留多份时选后者],
  [按键存值，还要按键顺序遍历], [`map` / `multimap`], [每个键只存一个值用前者，要保留多条记录用后者],
  [只判断有无、按键计数], [`unordered_set` / `unordered_map`], [平均常数时间；值域小而密时，下标数组更简单],
  [处理文本 / 一整排真假状态], [`string` / `bitset`], [前者按字节切分，后者可移位和逐位合并],
)
