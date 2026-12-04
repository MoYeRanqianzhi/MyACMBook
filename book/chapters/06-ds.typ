#import "../theme/theme.typ": *

= 基础数据结构

本章的模板默认数据规模在 `int` 范围内、内存够用，只在容易出错的地方单独提醒。各模板下标的起点不同，
用之前看清「用法」里写的约定：`seg`、`bit`、`dsu` 从 1 开始，`lseg`、`st` 从 0 开始。

== 栈、队列与单调结构 <sec:stacks-queues>

*栈*后进先出：`stack<int> s; s.push(x); s.top(); s.pop();`。*队列*先进先出：
`queue<int> q; q.push(x); q.front(); q.pop();`。`pop()` 不返回被弹出的元素，要用它就先取出来再弹；
空的栈和队列不能取元素，也不能弹出。这些操作都是 $O(1)$。

=== 单调栈：右边第一个更大的数

对每个位置，求它右边第一个严格大于它的数在哪里。
#idea[从右往左扫，栈里存下标。处理位置 `i` 时，先把栈顶不大于 `a[i]` 的下标都弹掉：它们既不比 `a[i]` 大，
  位置又比 `i` 远，对左边的位置不会再有用。弹完后栈顶就是答案，栈空说明没有。每个下标只进栈、出栈各一次。]
#code-file("/code/ds/mono-stack.cpp", title: "右边第一个更大", note: [$O(n)$])
#usage[`auto p = nextGreater(a);`，`a` 是下标从 0 开始的 `vector<ll>`。`p[i]` 是答案的下标，没有时为 `-1`。
  例如 `{2, 2, 3, 1}` 得到 `{2, 2, -1, -1}`。]
#warn[求严格更大时，相等的值也要弹掉。改成求「大于或等于」时，只弹严格更小的值。]

=== 所有子数组的最小值之和 <tpl:minimum-sum>

让位置 $i$ 负责那些以它为*最靠右的最小值*的子数组。左边遇到第一个严格小于它的数时停下，记下标为 $L$；右边遇到第一个小于或等于它的数时停下，记为 $R$。没有这样的数时分别取 $-1$ 和 $n$。子数组的左端点有 $i-L$ 种选法，右端点有 $R-i$ 种选法，所以位置 $i$ 贡献 $a_i (i-L)(R-i)$。两个边界可以在一次扫描中求出：维护一个值严格递增的栈，位置 $i$ 被位置 $r$ 弹出时，$R = r$，弹出后的栈顶就是 $L$。
#code-file("/code/ds/minimum-sum.cpp", title: "出栈时结算最小值的贡献", note: [时间、空间均为 $O(n)$])
#usage[`minimumSum({2,2})` 返回 6。第一个 2 负责一个子数组，第二个 2 负责两个，其中包括整个数组。空数组返回 0。]
#warn[两端不能都用严格小于，否则两个 2 都会把整个数组算进去。相乘前先转成 `ll`，每个位置的贡献和最后的总和都要能用 `ll` 表示。]

#block(breakable: false)[
=== 单调队列：滑动窗口最小值

长度为 $k$ 的窗口从左往右每次移一格，求每个窗口里的最小值。
#idea[双端队列里存下标，对应的值从队首到队尾递增。新元素从队尾进入前，先弹掉队尾所有不小于它的元素：
  它们比新元素大，又比新元素先离开窗口，不可能再成为最小值。队首的下标离开窗口时从队首弹出。
  每个下标进出队列各一次。]
]

#code-file("/code/ds/mono-queue.cpp", title: "滑动窗口最小值", note: [$O(n)$])
#usage[`auto b = windowMin(a, k);`，要求 `k >= 1`，`a` 的下标从 0 开始。`b[i]` 是窗口 `[i, i + k)` 的最小值，
  共 $n - k + 1$ 个；`k > n` 时返回空数组。]
#warn[判断队首是否离开窗口要看下标，不能看值：值相同的元素离开的时间不同。]

== 并查集 <tpl:dsu>

维护若干个集合，支持合并两个集合、查询两个元素是否在同一集合。最常见的用途是动态加边、判断两点是否连通。
#idea[每个集合是一棵树，树根是集合的代表。合并时把小树挂到大树下面；查找根时把沿途的点直接挂到根上（路径压缩）。
  两项优化一起用，单次操作的均摊时间几乎是常数。]
#block(breakable: false)[
#code-file("/code/ds/dsu.cpp", prefix: "dsu", title: "按大小合并与路径压缩", note: [均摊近似 $O(1)$])
]
#usage[`DSU d(n);` 建立元素 `1..n`。`d.merge(u, v)` 合并两个集合，原来已在同一集合时返回 `false`；
  `d.same(u, v)` 判断是否在同一集合；`d.size(u)` 返回 `u` 所在集合的大小；`d.find(u)` 返回代表元。]
#warn[代表元会随着合并改变，不要把 `find` 的结果长期存起来。多组数据时重新构造，或调用 `d.init(n);`。
  并查集不支持拆开集合（删边）；需要撤销时用 @sec:rollback-dsu。]

#block(breakable: false)[
=== 带权并查集 <sec:weighted-dsu>

题目给出一系列「$v$ 比 $u$ 大 $w$」的关系，要判断是否矛盾，或者询问两个元素之间的差。
#idea[每个点记录它比父结点大多少。路径压缩时把沿途的差累加起来，得到它比根大多少。合并两个集合时，
  根据给出的关系算出两个根之间的差。]
]

#code-file("/code/ds/weighted-dsu.cpp", title: "差值约束", note: [均摊近似 $O(1)$])
#usage[`WeightedDSU d(n); d.merge(1, 2, 7);` 表示加入 $w_2 - w_1 = 7$，元素为 `1..n`。`merge` 返回 `false`
  表示与已知关系矛盾，这条关系不会加入；重复给出相符的关系返回 `true`。
  `auto diff = d.difference(1, 2);` 在两者连通时 `*diff` 为 $7$，不连通时为 `nullopt`。]
#warn[参数顺序决定差值的正负：`merge(u, v, w)` 和 `difference(u, v)` 都表示 $w_v - w_u$。
  差值累加可能很大，所有中间结果都要在 `long long` 范围内。]

=== 可撤销并查集 <sec:rollback-dsu>

需要把并查集退回到之前某个时刻的状态时使用，常见于搜索回溯和离线的按时间分治。
#idea[只按大小合并，不做路径压缩，这样每次合并只改动一个根的父指针，记录下来，倒着恢复即可。]
#code-file("/code/ds/rollback-dsu.cpp", title: "记录与回滚", note: [合并、查询 $O(log n)$])
#usage[`RollbackDSU d(n); int s = d.snapshot(); d.merge(u, v); d.rollback(s);`。元素为 `1..n`，
  `same`、`size` 与普通并查集相同。`snapshot()` 返回当前已成功合并的次数，`rollback(s)` 撤销之后的所有合并，
  耗时与撤销的次数成正比。]
#warn[不能加路径压缩，否则回滚无法恢复。回滚只能退回到当前历史中的某个时刻：退回之后，
  之前保存的、更晚时刻的记录就失效了。]

== ST 表 <tpl:st>

数组不修改，要多次查询区间最小值、最大值或最大公约数时，用 ST 表，每次查询 $O(1)$。
#idea[预处理每个位置开始、长度为 $2^k$ 的区间的答案。查询 $[l, r]$ 时，取两个长度为 $2^k$ 的区间分别贴住左右两端，
  它们合起来恰好盖住 $[l, r]$。中间重叠的部分被算了两次，对最小值、最大值、gcd 没有影响。]
#block(breakable: false)[
#code-file("/code/ds/st.cpp", prefix: "st", title: "静态区间查询", note: [预处理 $O(n log n)$，查询 $O(1)$])
]
#usage[`SparseTable<ll> st(a);` 默认求最小值，`a` 的下标从 0 开始；`st.query(l, r)` 查询闭区间 $[l, r]$，
  要求 `0 <= l <= r < n`。求最大值时传入合并函数：
  `SparseTable<ll> st(a, [](const ll& x, const ll& y) { return max(x, y); });`。]
#warn[合并运算要满足结合律，且两个相同的值合并后仍是原值（幂等律）。不要求交换律。区间和不行，要用前缀和或树状数组。]

== 树状数组 <tpl:bit>

支持单点加、求前缀和，两种操作都是 $O(log n)$。代码比线段树短，常数也小，「单点改、区间求和」时首选。
#idea[`t[i]` 存的是以 `i` 结尾、长度为 `i & -i` 的一段的和。求前缀和时从 `i` 往前一段段地拼；
  修改 `i` 时，把所有包含 `i` 的段都更新一遍。]
#block(breakable: false)[
#code-file("/code/ds/bit.cpp", prefix: "bit", title: "单点加、区间和、第 k 小", note: [单次 $O(log n)$])
]
#usage[`BIT<ll> b(n);` 建立下标 `1..n`、初值全为 0 的数组。`b.add(i, v)` 令第 `i` 项加 `v`；`b.sum(i)` 求前 `i` 项的和，
  `sum(0) = 0`；`b.query(l, r)` 求闭区间 $[l, r]$ 的和，`l > r` 时为 0。所有位置都非负时，`b.kth(k)` 返回前缀和
  第一次达到 `k` 的下标，不存在时返回 `n + 1`。把值域当下标、`add(x, 1)` 表示插入 `x`，`kth(k)` 就是第 $k$ 小。]
#warn[下标必须从 1 开始：`add(0, v)` 会死循环，因为 `0 & -0` 等于 0。]

=== 区间加、单点查 <sec:bit-range-point>

修改是「给一段区间都加上 $v$」、查询只问一个位置的值时，对差分数组建树状数组。
#idea[令 $d_i = a_i - a_(i-1)$。给 $[l, r]$ 加 $v$ 只改两处：$d_l$ 加 $v$，$d_(r+1)$ 减 $v$。
  $a_i$ 等于 $d$ 的前缀和。]
#block(breakable: false)[
#code-file("/code/ds/bit-range-point.cpp", title: "差分树状数组", note: [单次 $O(log n)$])
]
#usage[需要先抄上 @tpl:bit 的 `BIT`。`RangeAddPoint b(n); b.add(2, 4, 7);` 给 $[2, 4]$ 都加 7，之后 `b.get(3)` 为 7。
  下标 `1..n`，初值全为 0；有初值时对每个 `i` 调用 `b.add(i, i, a[i])`。]
#warn[差分数组可能有负数，不能在它上面用 `kth`。]

=== 区间加、区间和 <sec:bit-range-sum>

修改是区间加、查询是区间和时，用两个树状数组就够了，不必写懒标记线段树。
#idea[前 $i$ 项的和 $sum_(j=1)^i a_j = sum_(j=1)^i (i - j + 1) d_j = i sum d_j - sum (j - 1) d_j$。
  两个树状数组分别维护 $d_j$ 和 $(j - 1) d_j$ 的前缀和。]
#block(breakable: false)[
#code-file("/code/ds/bit-range-sum.cpp", title: "两个树状数组", note: [单次 $O(log n)$])
]
#usage[需要先抄上 @tpl:bit 的 `BIT`。`RangeAddSum b(n); b.add(2, 4, 7);` 之后 `b.query(1, 3)` 为 14。
  下标 `1..n`，初值全为 0，修改和查询都是闭区间。]
#warn[中间量 `i * b1.sum(i)` 比答案大得多，要确认它不会溢出 `long long`。区间赋值不能用这个模板。]

=== 二维树状数组 <sec:bit-2d>

矩阵的单点加、子矩阵求和。和一维一样先求左上角前缀和，再用容斥原理得到任意子矩阵的和。
#block(breakable: false)[
#code-file("/code/ds/bit-2d.cpp", title: "单点加与子矩阵和", note: [单次 $O(log n log m)$])
]
#usage[`BIT2D b(n, m); b.add(2, 3, 7);` 给第 2 行第 3 列加 7，`b.query(1, 1, 2, 3)` 求左上角 $(1, 1)$、右下角 $(2, 3)$
  的子矩阵和，结果为 7。行、列都从 1 开始，四条边都包含在内。]
#warn[内存是 $n times m$ 个 `long long`，$n = m = 5000$ 时已约 200 MB，先算清楚再开。]

== 线段树：区间加与区间和 <tpl:seg>

支持区间加、区间求和，每次 $O(log n)$。只需要这两种操作时用它；其他操作组合见 @tpl:lseg。
#idea[每个结点管一段区间，存这段的和。给整段加 $v$ 时，段和加上 $v times$ 段长，并在结点上记一个「懒标记」，
  暂时不往下改；以后要访问它的子结点时，再把标记传下去。]
#code-file("/code/ds/seg.cpp", prefix: "seg", title: "区间加、区间和", note: [单次 $O(log n)$])
#usage[`SegTree t(n);` 建立下标 `1..n`、初值全为 0 的数组。`t.add(l, r, v)` 给闭区间 $[l, r]$ 加 `v`，
  `t.query(l, r)` 求闭区间的和，要求 `1 <= l <= r <= n`。有初值时对每个 `i` 调用 `t.add(i, i, a[i])`。]
#warn[这个模板的下标从 1 开始、区间两端都包含，和下一节的 `lseg` 不同，混用时要换算。数组开 $4n$ 个结点。]

== 通用懒标记线段树 <tpl:lseg>

修改和查询换成别的组合（区间赋值、区间最大值、区间乘等）时，用这个框架：树的部分不动，只改 `Info`（结点存的信息）
和 `Tag`（懒标记）。
#idea[`Info` 要定义两段信息怎样合并（`operator+`），以及打上标记后怎样变化；`Tag` 要定义两个标记怎样复合：
  `old.apply(t)` 表示先做 `old`，再做 `t`。`Info()` 必须是「空段」，与任何信息合并都不改变它；`Tag()` 必须是
  「什么也不做」的标记。]
#code-file("/code/ds/lseg.cpp", prefix: "lseg", title: "通用框架（默认：区间加、区间和）", note: [单次 $O(log n)$])
#usage[`LazySeg t(n);` 建立 $n$ 个值为 0 的元素，下标 `0..n-1`。`t.rangeApply(l, r, Tag{7})` 给 $[l, r)$ 加 7，
  `t.query(l, r).sum` 求 $[l, r)$ 的和，`t.modify(i, Info{x, 1})` 把第 `i` 个元素改为 `x`。区间都是*左闭右开*，
  `l == r` 表示空区间。有初值时构造 `vector<Info> init(n)`，令 `init[i] = {a[i], 1}`，再 `LazySeg t(init);`。]
#warn[每个元素的 `len` 要设为 1，否则区间加时和不会变。]

下面三种改法各自独立：选一种，把上面从 `struct Tag` 到 `Info operator+` 的部分*整体换掉*，`struct LazySeg`
保持不变。用法和区间约定与上面相同。

#block(breakable: false)[
=== 区间赋值、区间和 <sec:lseg-assign>

把一段元素都改成同一个值。标记里用一个 `bool` 记录「有没有赋值」，以区分「赋值为 0」和「没有标记」；
新的赋值覆盖旧的。
#code-file("/code/ds/lseg-assign.cpp", title: "区间赋值")
]
#usage[`t.rangeApply(l, r, Tag{7, true});` 把 $[l, r)$ 都改为 7。赋值为 0 写 `Tag{0, true}`。]

=== 区间加、区间最大值 <sec:lseg-max>

一段都加上同一个数，最大值也加上这个数。空段没有最大值，用 `len == 0` 识别。
#block(breakable: false)[
#code-file("/code/ds/lseg-max.cpp", title: "区间加、区间最大值")
]
#usage[`t.rangeApply(l, r, Tag{7});` 给 $[l, r)$ 加 7；`auto ans = t.query(l, r);`，`ans.len != 0` 时 `ans.mx` 是最大值。]
#warn[判断空段要看 `len`，不要看 `mx == -LINF`：合法的值也可能非常小。]

=== 区间乘加、区间和取模 <sec:lseg-affine>

把一段的每个数 $x$ 都变成 $a x + b$。标记记作 $(a, b)$；先做 $(a_1, b_1)$ 再做 $(a_2, b_2)$，
结果是 $a_2 (a_1 x + b_1) + b_2$，即 $(a_1 a_2, b_1 a_2 + b_2)$：旧的加数也要乘上新的乘数。
#code-file("/code/ds/lseg-affine.cpp", title: "区间乘加并取模")
#usage[`t.rangeApply(l, r, Tag{a, b});`，`t.query(l, r).sum` 是对 `MOD` 取模后的和。只乘写 `Tag{a, 0}`，
  只加写 `Tag{1, b}`，赋值为常数 $c$ 写 `Tag{0, c}`。初值和 `a`、`b` 都要先化到 $[0, "MOD")$ 内，
  负数用 `(x % MOD + (ll)MOD) % MOD`。]
#warn[乘法和加法的先后不能交换。换模数时，不仅要检查每个乘积，还要保证两个乘积相加后、取模前不会溢出 `ll`。]

叶子上也记着它经历过的变换，但叶子没有儿子，不需要再下传。
#diagram(include "/book/figures/affine-push.typ", caption: [从 `[1,2]` 出发，左边加 1 再整段乘 2，下传会清空根的标记，但根的和仍是 8。])

== 线段树的四种变形 <sec:segment-variants>

=== 找区间内第一个不小于 $x$ 的位置 <sec:seg-first>

数组有单点修改，询问 $[l, r]$ 内第一个大于或等于 $x$ 的位置。
#idea[每个结点存区间最大值。最大值小于 $x$ 的段里不可能有答案，直接跳过；否则先进左儿子，左边找不到再进右儿子。
  这样一次查询就是 $O(log n)$，不需要在外面套二分。]
#block(breakable: false)[
#code-file("/code/ds/seg-first.cpp", title: "第一个不小于 x 的位置", note: [单次 $O(log n)$])
]
#usage[`FirstGE t(n);` 建立下标 `1..n`、初值全为 0 的数组。`t.set(i, v)` 把第 `i` 项改为 `v`；
  `t.first(l, r, x)` 返回 $[l, r]$ 内第一个不小于 `x` 的下标，没有时返回 `-1`。]
#warn[这种剪枝只适用于「某个位置满足条件」这类询问，靠的是「段内最大值不够就整段跳过」。]

=== 权值线段树：第 $k$ 小 <sec:seg-kth>

动态插入、删除数，询问当前第 $k$ 小。这里线段树的下标是*数值*，每个叶子存这个数出现了几次。
#idea[从根往下走：左子树里的数的个数不少于 $k$，第 $k$ 小就在左边；否则走到右边，$k$ 减去左边的个数。]
#block(breakable: false)[
#code-file("/code/ds/seg-kth.cpp", title: "插入、删除、第 k 小", note: [单次 $O(log m)$])
]
#usage[`CountSeg t(m);` 值域为 `1..m`。`t.add(x, 1)` 插入一个 `x`，`t.add(x, -1)` 删除一个 `x`；`t.kth(k)` 返回第 $k$ 小的值，
  `k` 不在 $[1, "总个数"]$ 内时返回 0。数值范围很大时，先把所有可能出现的数排序去重，用排名代替数值（离散化）。]
#warn[删除前要确认这个数确实存在，出现次数不能减成负数。]

=== 动态开点线段树 <sec:seg-dynamic>

坐标范围很大（例如 $[-10^9, 10^9]$），但修改的点不多，开不下完整的线段树时，只给访问到的结点分配空间。
#idea[结点的左右儿子用编号表示，编号 0 表示「这棵子树还不存在，全是 0」。修改时沿路新建结点，查询遇到 0 直接返回 0。]
#code-file("/code/ds/seg-dynamic.cpp", title: "单点加、区间和", note: [单次 $O(log U)$，$U$ 为坐标范围])
#usage[`DynamicSum t(lo, hi);` 坐标范围为闭区间 `[lo, hi]`，可以有负数。`t.add(x, v)` 令坐标 `x` 加 `v`；
  `t.query(l, r)` 求闭区间 $[l, r]$ 的和。$q$ 次修改最多新建 $q log U$ 个结点。]
#warn[结点存在 `vector` 里，新建结点时 `vector` 可能扩容，之前取得的结点引用会失效；递归时用编号访问，不要持有引用。]

=== 翻转一个括号后，区间还合法吗 <tpl:lseg-brackets>

把左括号记作 $+1$，右括号记作 $-1$。一个区间能配平，当且仅当总和为 0，并且每个前缀的和都不为负。某个前缀的和为负，说明有一个右括号前面已经没有左括号可以和它配对；总和为正，说明有左括号到最后也没配上。拼接两段时，一个前缀要么完全落在左段里，要么是整个左段再接上右段的一个前缀，所以拼接后的最小前缀和等于「左段的最小前缀和」与「左段总和加右段的最小前缀和」中较小的一个。每段只需要维护总和与最小前缀和这两个数。
#code-file("/code/ds/lseg-brackets.cpp", title: "替换 LazySeg 的 Info 和 Tag", note: [单点修改、区间查询均为 $O(log n)$])
#block(breakable: false)[
#usage[保留 @tpl:lseg 的 `LazySeg`，用括号对应的叶子建树，不要用 `LazySeg t(n)` 的默认叶子。
```cpp
LazySeg t(vector<Info>{bracket('('), bracket(')')});
t.modify(0, bracket(')'));
auto a = t.query(0, 2);
```
原串 `()` 合法，改成 `))` 后，总和 `a.sum` 和最小前缀和 `a.low` 都是 $-2$。]
#warn[`)(` 的总和也是 0，却不能配平，所以要同时检查 `a.sum == 0` 和 `a.low == 0`。要找区间内第一个和为负的前缀在哪里结束，就从左到右查看完整覆盖的段：已累积的和加上这一段的 `low` 仍不为负，说明负前缀不在这一段里，把这一段的总和累加进去，接着看下一段；否则负前缀就在这一段里，进入它的两个儿子，按同样的规则先看左儿子。]
]

== 堆与对顶堆 <sec:running-median>

`priority_queue<ll>` 是大根堆，堆顶最大；`priority_queue<ll, vector<ll>, greater<ll>>` 是小根堆，堆顶最小。
`push`、`pop` 是 $O(log n)$，`top` 是 $O(1)$；空堆不能取堆顶，也不能弹出。

=== 动态中位数

不断插入数，每次插入后询问当前的中位数。
#idea[用两个堆把数分成较小的一半和较大的一半：较小的一半放大根堆，较大的一半放小根堆。保持大根堆的元素个数等于
  小根堆，或者多一个，中位数就是大根堆的堆顶。]
#block(breakable: false)[
#code-file("/code/ds/running-median.cpp", title: "对顶堆求中位数", note: [插入 $O(log n)$，查询 $O(1)$])
#usage[`RunningMedian t; t.add(5); t.add(1); auto x = t.median();`，此时 `*x` 为 1。元素个数为偶数时返回
  较小的那个中位数；没有元素时返回 `nullopt`。]
#warn[题目要求偶数个时取两个中位数的平均值时，用 `lo.top()` 和 `hi.top()` 自己算，注意相加可能溢出，
  也注意是否要保留小数。这个模板不支持删除。]
]
