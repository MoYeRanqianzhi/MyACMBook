#import "../theme/theme.typ": *

= 基础数据结构

== 栈、队列与单调结构 <sec:stacks-queues>

*栈*后进先出，用 `stack<int> s; s.push(x); s.top(); s.pop();`。*队列*先进先出，用
`queue<int> q; q.push(x); q.front(); q.pop();`。只在非空时取元素或弹出；`pop()` 不返回值，
要保留首尾元素时先复制再弹。默认底层容器的这些操作都是常数级。

=== 单调栈：右侧第一个更大的位置

每个位置只问右边最近的严格更大元素，且不用更新数组时，从右向左维护候选下标。
#idea[若栈顶对应的值不大于当前值，它既回答不了当前位置，也不如当前位置适合回答更左边的位置，可以弹出。
  弹完后，若栈非空，栈顶就是最近的严格更大候选；否则无解。每个下标只入栈一次、出栈至多一次。]
#code-file("/code/ds/mono-stack.cpp", title: "右侧严格更大", note: [$O(n)$ 时间与空间])
#usage[在 `solve()` 前放模板。`auto p = nextGreater(a);`，其中 `a` 是 0 起点的 `vector<ll>`，长度装得下
  `int`。`p[i]` 返回 0 起点位置，无解为 `-1`。例如 `{2, 2, 3, 1}` 得到 `{2, 2, -1, -1}`。空数组返回空结果。]
#warn[严格更大要弹出相等值。改问右侧第一个大于或等于时，只弹出严格更小的值。]

#block(breakable: false)[
=== 单调队列：定长滑动窗口最小值

窗口宽度固定，每次右移一格，要求每个窗口的最小值时，用双端队列维护仍有机会成为最小值的下标。
#idea[队首只可能因超出左端而过期；队尾若不小于新值，既不更优又更早过期，直接弹出。
  每个下标进、出队最多各一次。]
]

#code-file("/code/ds/mono-queue.cpp", title: "滑动窗口最小值", note: [$O(n)$ 时间，队列 $O(k)$])
#usage[`auto b = windowMin(a, k);`，`k >= 1`，`a` 是 0 起点的 `vector<ll>`，长度装得下 `int`。
  `b[i]` 是窗口 `[i, i+k)` 的最小值；`k > n` 时没有完整窗口，返回空数组。结果数组单独占 $O(n)$ 空间。]
#warn[右端到 `k - 1` 才形成第一个完整窗口。用队首下标判断过期，不用值；相同值也有不同的过期时间。]

== 并查集 <tpl:dsu>

只加边、不删边，在线问两点是否连通或一个连通块多大时，用并查集维护连通块。
#idea[每块用一棵树表示，根是代表。合并时小树挂大树，查找时把路径缩短。]
#code-file("/code/ds/dsu.cpp", prefix: "dsu", title: "按大小合并与路径压缩", note: [初始化 $O(n)$，均摊近常数])
#usage[`DSU d(n); d.merge(1, 2);`，例中 `n >= 2`。按 `1..n` 编号。`d.merge(u, v)` 当且仅当两块原来不同才返回
  `true`；`d.same(u, v)` 判断连通；`d.size(u)` 返回块内点数；`d.find(u)` 返回当前代表。
  空集可构造但不能查询成员；内存 $O(n)$，`n + 1` 和块大小须装得进 `int`。]
#warn[代表可能随合并变化。每组数据重新构造，或 `d.init(n);`。普通并查集不能删除任意一条边。]

#block(breakable: false)[
=== 带权并查集：势能差 <sec:weighted-dsu>

题目不断给出形如「$v$ 比 $u$ 大 $w$」的约束，需判断矛盾或询问两点的差值时，在父边上存相对差。
#idea[令 `d[x]` 为当前点的势能减父节点势能；压缩路径时沿途相加。已连通时两者到根的差相减；
  合并时由给定等式算出两根的差，交换挂接方向就取反。]
]

#code-file("/code/ds/weighted-dsu.cpp", title: "差值约束", note: [构造 $O(n)$，操作均摊近常数，空间 $O(n)$])
#usage[`WeightedDSU d(n); d.merge(1, 2, 7);` 加入 $w_2 - w_1 = 7$，下标 `1..n`，例中 `n >= 2`。
  `merge` 返回 `false` 表示矛盾且不接受该约束；重复且相符仍返回 `true`。
  `auto diff = d.difference(1, 2);`，有值时 `*diff` 为 $7$，不连通时是 `nullopt`。]
#warn[顺序颠倒，差值符号也颠倒。包括 `diff + d[u]` 在内的所有中间结果都必须装得下 `long long`，不仅是给定的边权。构造时 `n + 1` 须装得进 `int`。]

=== 可撤销并查集 <sec:rollback-dsu>

搜索回溯或离线按时间分治中，需要回到保存时的连通状态时，用可撤销并查集。
#idea[保留按大小合并，禁止路径压缩。每次成功合并只记录被挂接的根；逆序拆开就能恢复父节点和块大小。]
#code-file("/code/ds/rollback-dsu.cpp", title: "保存快照与回滚", note: [合并及查询 $O(log n)$])
#usage[`RollbackDSU d(n); int s = d.snapshot(); d.merge(u, v); d.rollback(s);`。
  下标为 `1..n`，`same` 和 `size` 同普通并查集。构造耗时 $O(n)$，`n + 1` 须装得进 `int`。`merge` 仅在两块不同且实际合并时返回 `true`。
  快照是当前成功合并数，保存 $O(1)$，撤销 $k$ 次成功合并用 $O(k)$；总空间 $O(n)$。]
#warn[只能退到当前操作序列的前缀。一次回滚后，不能拿被丢弃分支的快照去恢复那条分支。快照编号须来自当前历史，不能是负数；不要加入路径压缩。]

== ST 表 <tpl:st>

数组从建表到查询都不变，且许多区间要查最小值、最大值或最大公约数时，可用 ST 表。
#idea[先算出所有长度为 $2^k$ 的区间答案。查询时从两端各取一个不超过区间长度的最大幂长块；
  两块覆盖整个区间，重叠元素重复合并不改变结果。]
#block(breakable: false)[
#code-file("/code/ds/st.cpp", prefix: "st", title: "静态区间查询", note: [预处理 $O(n log n)$，查询 $O(1)$])
]
#usage[`SparseTable<ll> st(a); ll x = st.query(0, 2);`，`a` 至少有 3 项，返回前 3 项的最小值。
  `a` 从 0 编号，长度加一须装得进 `int`；查询须满足 `0 <= l <= r < n`，两端都取。最大值可用
  `SparseTable<ll> st(a, [](const ll& x, const ll& y) { return max(x, y); });`。
  默认和上述最大值的每次合并为常数级，空间 $O(n log n)$。]
#warn[合并操作必须满足结合律，且相同块重复合并不改变结果。区间和不能这样查；空区间也不能调用 `query`。]

== 树状数组 <tpl:bit>

下标固定、要单点加和区间求和时，树状数组比线段树短。频次非负时还能查第 $k$ 个元素的位置。
#idea[结点 `t[i]` 存以 `i` 结尾、长度为 `i & -i` 的一块。往前拼整块得前缀和；点更新沿包含该点的块向上走。]
#block(breakable: false)[
#code-file("/code/ds/bit.cpp", prefix: "bit", title: "单点加、区间和与前缀查找", note: [操作 $O(log n)$])
]
#usage[`BIT<ll> b(n); b.add(2, 7); ll s = b.query(1, 2);`，例中 `n >= 2`，数组初始为零，`s` 得到 `7`。
  `add(i, v)` 在 `1..n` 加 `v`，`sum(i)` 求 `[1, i]`，要求 `0 <= i <= n`，`sum(0)` 为零；`query(l, r)` 两端都取，非空时须在 `1..n` 内，
  `l > r` 返回零。若各位置非负且 `k >= 1`，`b.kth(k)` 返回最小的前缀和至少为 `k` 的下标，找不到返回 `n+1`。
  初始化和空间均为 $O(n)$。]
#warn[别用 `add(0, v)`，零的 `lowbit` 为零，会死循环。和的类型要容纳所有中间值，`kth` 的前缀必须单调。
  树状数组的 `int` 下标更新可能加到界外，`n` 应小于 $2^30$，实际通常先受内存限制；下列变形的每一维也须满足这个上限。]

=== 区间加、单点查 <sec:bit-range-point>

当每次修改覆盖区间、查询只看一个位置时，改为在这段区间的两端更新差分。
#idea[令 $d_i = a_i-a_(i-1)$，$a_0 = 0$。给 `[l, r]` 加 `v`，只需 `d[l] += v` 与
  `d[r+1] -= v`；查 `a[i]` 就查差分的前缀和。]
#block(breakable: false)[
#code-file("/code/ds/bit-range-point.cpp", title: "差分树状数组", note: [操作 $O(log n)$])
]
#usage[先抄 @tpl:bit 的 `BIT`，再抄上方结构。`RangeAddPoint b(n); b.add(2, 4, 7); ll x = b.get(3);`，
  要求 `n >= 4`，左右端点都取，下标 `1..n`，结果 `7`。初值非零可逐点 `add(i, i, a[i])`，首次构造
  $O(n)$、逐点填初值 $O(n log n)$，空间 $O(n)$。]
#warn[差分可能是负数，不能对它用 `kth`。`-v`、差分和前缀中间值都须可表示。]

=== 区间加、区间和 <sec:bit-range-sum>

只有加法修改与区间求和时，可用两棵树状数组代替懒标记线段树。
#idea[求前 $i$ 项的和时，$d_j$ 在前缀里出现 $i-j+1$ 次。分别维护 $d_j$、$(j-1)d_j$ 的前缀，
  用 `i * b1.sum(i) - b2.sum(i)` 得到原数组前缀和。]
#block(breakable: false)[
#code-file("/code/ds/bit-range-sum.cpp", title: "两棵树状数组", note: [操作 $O(log n)$])
]
#usage[先抄 @tpl:bit 的 `BIT`。`RangeAddSum b(n); b.add(2, 4, 7);` 后 `b.query(1, 3)` 为 `14`，
  要求 `n >= 4`。数组初始为零、下标 `1..n`，修改和查询都是闭区间。`prefix(0)` 为零；构造和空间 $O(n)$。]
#warn[除了答案，`-v`、`v * (i - 1)`、加权差分和 `i * b1.sum(i)` 也不得溢出。区间赋值不是加法，不能套这个模板。]

=== 二维树状数组 <sec:bit-2d>

稠密矩阵的单点变化、子矩形求和可用二维树状数组。和一维一样，先算左上前缀，再用容斥取目标。
#block(breakable: false)[
#code-file("/code/ds/bit-2d.cpp", title: "单点加与矩形和", note: [操作 $O(log n log m)$])
]
#usage[`BIT2D b(n, m); b.add(2, 3, 7); ll s = b.query(1, 1, 2, 3);`，要求 `n >= 2, m >= 3`，
  初始全零，`s` 得到 `7`。行、列从 1 起，矩形的四条边都取。`sum(x, y)` 是到 `(x, y)` 的左上前缀，允许下标为 0，此时返回零。
  构造与空间 $O(n m)$，和用 `long long`。]
#warn[计算内存时乘的是行数和列数，不是相加。更新和查询的行、列须在矩阵内，矩形左上角不得在右下角的下方或右方。所有中间和都须装得下。]

== 线段树：区间加与区间和 <tpl:seg>

要做区间修改和区间汇总时，可把数组递归切成左右两个相邻区间。这里的 `seg` 专用于区间加和求和。
#idea[整段加 `v` 时，段和增加 `v * 段长度`；把 `v` 也存成标记。以后只访问子段时才把标记下传。]
#code-file("/code/ds/seg.cpp", prefix: "seg", title: "区间加、区间和", note: [修改与查询 $O(log n)$])
#usage[`SegTree t(n); t.add(2, 4, 7); ll s = t.query(1, 3);`，要求 `n >= 4`，初始全零，结果 `14`。
  下标 `1..n`，区间 `[l, r]` 两端都取，调用时要求 `1 <= l <= r <= n`。
  有初值时可逐点 `t.add(i, i, a[i]);`；构造、重新 `init(n)` 与空间都为 $O(n)$。]
#warn[区间和、标记累积与乘区间长度的结果都须装进 `long long`。模板按 `4*n+4` 分配两份数组，先核对内存，
  也要让这项大小计算装得进 `int`。这一节不是下一节所用的 0 起点半开区间。]

== 通用懒标记线段树 <tpl:lseg>

需要区间加、区间赋值等不同的修改与汇总时，保留树的递归框架，只换区间信息与标记。
#idea[`Info()` 是合并单位元；`Tag()` 是无操作。`info[p]` 已计入这个结点的标记；子结点还没有，所以向下递归前
  `push`。`old.apply(t)` 的顺序是先做旧标记，再做 `t`。]
#block(breakable: false)[
#code-file("/code/ds/lseg.cpp", prefix: "lseg", title: "通用框架：默认区间加、区间和", note: [构造 $O(n)$，操作 $O(log n)$])
]
#usage[`LazySeg t(5); t.rangeApply(1, 4, Tag{7}); ll s = t.query(0, 3).sum;`，结果 `14`。
  单点下标 `0..n-1`，`modify(i, Info{x, 1})` 是单点赋值。范围 `[l, r)` 不含 `r`，要求 $0 <= l <= r <= n$；
  从原数组建树时传 `vector<Info>`，每个元素用 `{a[i], 1}`。空查询回 `Info()`，空修改无效果，空间 $O(n)$。]
#warn[把叶子长度填成 `1`；空段长度才是 `0`。区间和、标记累积和乘积均须放得下。`n == 0` 时只能做空区间操作；分配大小 `4 * max(1, n)` 须装进 `int`。]

下列三种替换各自独立。选一种，*整体替换*上方从 `struct Tag` 到 `Info operator+` 定义结束的部分，
原样保留后面的 `struct LazySeg`；不能同时抄入多套 `Info` 或 `Tag`。区间约定与复杂度不变。

#block(breakable: false)[
=== 区间赋值、区间和 <sec:lseg-assign>

一段元素要全部改成给定值时，用一个布尔量区分「没有赋值」与「赋值为零」。新赋值覆盖旧标记。
#code-file("/code/ds/lseg-assign.cpp", title: "赋值优先于旧赋值")
]
#usage[`LazySeg t(n); t.rangeApply(l, r, Tag{7, true});` 把 `[l, r)` 设为 `7`；取 `t.query(l, r).sum`。
  置零写 `Tag{0, true}`。建树及单点修改均用 `Info{x, 1}`；乘长度及所有和仍用 `long long`。]

=== 区间加、区间最大值 <sec:lseg-max>

每项加同一个数时，最大值也加这个数。空段不参与取最大，`len` 用来判断是不是空段。
#block(breakable: false)[
#code-file("/code/ds/lseg-max.cpp", title: "最大值不受空段哨兵影响")
]
#usage[`LazySeg t(n); t.rangeApply(l, r, Tag{7});`，用 `auto ans = t.query(l, r);`，
  `ans.len != 0` 时 `ans.mx` 才是答案。初值仍用 `Info{x, 1}`，`LazySeg t(n)` 则从全零开始。]
#warn[合法值可以小于 `-LINF`。不要单靠 `ans.mx == -LINF` 判断空段，且加法标记与元素累加不可溢出。]

#block(breakable: false)[
=== 区间乘加、取模区间和 <sec:lseg-affine>

每次把 $x$ 变为 $a x + b$ 时，把标记记作乘数和加数。两次变换复合后，旧加数也要乘新乘数。
#code-file("/code/ds/lseg-affine.cpp", title: "按顺序复合仿射标记并取模")
#usage[`LazySeg t(n); t.rangeApply(l, r, Tag{a, b});`，`t.query(l, r).sum` 是对 `MOD` 取模的和。
  初始值、单点赋值，以及传入的 `a` 和 `b` 都先规范到 `[0, MOD)`，负数用 `(x % MOD + (ll)MOD) % MOD`。
  单独乘用 `Tag{a, 0}`，单独加用 `Tag{1, b}`，赋常数也可用 `Tag{0, b}`。默认 `MOD` 时中间值用 `long long`。]
#warn[乘加顺序不可交换；换掉 `MOD` 时须取正数，并检查乘积和中间和能否装入 `long long`。]
]

== 线段树的三种变形 <sec:segment-variants>

=== 在线段树上找第一个达标位置 <sec:seg-first>

数组有单点修改，要找 `[l, r]` 内第一个大于或等于 `x` 的位置；不要求数组有序。区间最大值不足 `x` 的段可以跳过。
#idea[遇到可能有解的段先去左儿子，左边无解才去右儿子。不在查询区间的段也跳过，不需要在外层再做一遍二分。]
#block(breakable: false)[
#code-file("/code/ds/seg-first.cpp", title: "最大值剪枝找首个达标位置", note: [更新与查询 $O(log n)$])
]
#usage[`FirstGE t(5); t.set(3, 7); int i = t.first(1, 5, 6);` 得到 `3`，找不到为 `-1`。
  初值全零，`n >= 1`，`4 * n + 4` 须装进 `int`。下标 `1..n`，查询为非空闭区间。值和阈值均可用完整的 `long long` 范围，
  构造与空间为 $O(n)$；初始元素非零时逐点 `set`。]
#warn[最大值只回答「该段是否可能有达标位置」。若题目改问整段满足某条件，不能照搬这个剪枝。]

=== 权值线段树：第 $k$ 小 <sec:seg-kth>

动态插入、删除数值并询问第 $k$ 小时，树的结点不表示原数组位置，而表示一段*值域*里的元素总数。
#idea[若左子树的出现次数至少是 `k`，第 `k` 小就在左边；否则去右边并扣掉左边的次数。]
#block(breakable: false)[
#code-file("/code/ds/seg-kth.cpp", title: "按频次下降查秩", note: [更新与查询 $O(log m)$])
]
#usage[`CountSeg t(m); t.add(3, 2); t.add(1, 1);`，在 `m >= 3` 时 `t.kth(2)` 返回 `3`。
  值域编号 `1..m`，`add(x, -1)` 删掉一个 `x`；秩也从 1 起，超出总数或不为正返回 `0`。
  建树与空间 $O(m)$，要求 $1 <= m <= 2^29$ 且内存足够，总出现次数须装进 `long long`。值域太大且候选值可预知时，先排序去重，按秩压到 `1..m`，
  查得 `p > 0` 后用 `keys[p - 1]` 还原。]
#warn[同值重复出现时不能当成一个元素。删前保证频次足够；负频次破坏下降依据。]

=== 动态开点：稀疏坐标上的区间和 <sec:seg-dynamic>

坐标范围特别大，但实际更新的点不多，不能开整棵线段树时，预留根结点，其他结点只在更新经过的路径上分配。
#idea[编号 `0` 的子树表示一整段初值零，查询遇到它直接返回零。子结点用 `vector` 中的下标表示；扩容会移动结点，但下标不变。]
#code-file("/code/ds/seg-dynamic.cpp", title: "单点加、区间求和", note: [修改均摊、查询最坏 $O(1 + log U)$])
#usage[`DynamicSum t(-1000000000, 1000000000); t.add(-5, 7);` 后 `t.query(-5, 20)` 返回 `7`。
  坐标可以是负数、零或正数，构造时要求 `lo <= hi`，点和查询闭区间 `[l, r]` 都在 `[lo, hi]` 内。
  初始全零，$U$ 为值域长度。计入根结点，$q$ 次更新后共存 $O(1 + q log U)$ 个结点，查询不分配。]
#warn[必须让 `hi - lo`、每次加法和结点编号不溢出；例如坐标可取 $[-10^18, 10^18]$，结点总数仍
  受 `int` 与内存限制。递归调用可能让 `vector` 扩容，不要用结点引用跨过递归。]

== 堆与对顶堆 <sec:running-median>

用 `priority_queue<ll>` 取最大值，用 `priority_queue<ll, vector<ll>, greater<ll>>` 取最小值。
`push(x)` 用均摊 $O(log n)$，`pop()` 用 $O(log n)$，`top()` 用 $O(1)$；空堆不能取顶或弹出。

=== 插入流的中位数

输入不断插入数值、每次插入后要读中位数时，用两个堆分别保存较小与较大的两半。
#idea[左边是大根堆，右边是小根堆；左边的数都不大于右边。左边与右边同样多，或只多一个；若超出就挪动堆顶。]
#block(breakable: false)[
#code-file("/code/ds/running-median.cpp", title: "对顶堆在线维护中位数", note: [插入均摊 $O(log n)$，查询 $O(1)$])
#usage[`RunningMedian t; t.add(5); t.add(1); auto x = t.median();`，此时 `*x == 1`。
  空集合返回 `nullopt`；奇数个取正中，偶数个取靠小的一个。允许重复值和 `long long` 的极值，空间 $O(n)$。]
#warn[非空且为偶数个、题目要求取平均时，取 `lo.top()` 与 `hi.top()`，先扩宽类型再相加，并按题意保留小数。这个模板没有删除操作。]
]
