#import "../theme/theme.typ": *
#set table.cell(breakable: false, inset: (x: 4pt, y: 3pt))
#let api = ftable.with(columns: (2.55fr, 2.9fr, 1fr), header: ([调用], [结果与前提], [时间]))

= 算法与库函数手册 <sec:stl-library>

== algorithm：排序、查找和排列 <sec:stl-algorithm>

下表中 `l`、`r` 是同一个序列上的迭代器，表示左闭右开区间 `[l, r)`，区间长度为 $n$。`all(v)` 是主模板中的宏，
展开为 `v.begin(), v.end()`。`pred` 是对一个元素返回真或假的函数；`cmp(a, b)` 返回 `true` 表示 `a` 应该排在 `b` 前面。
比较函数必须给出严格弱序。自己不能排在自己前面，所以不能用 `<=`。若两项彼此都不排在对方前面，就称它们等价，不要求 `a == b`。「排在前面」和这种等价关系都要满足传递性。
表中 `It`、`Out` 分别表示输入区间的位置类型和输出位置类型，`Pair` 是 `pair<It, It>`，`D` 是迭代器的有符号距离类型；写代码时可以用 `auto` 接收。`T` 表示元素类型，`k` 表示个数。使用主模板 `sz` 时，区间长度不能超过 `INT_MAX`。
比较函数不满足这些要求时，`sort` 可能给出错误结果，甚至越界崩溃。除非另有说明，表中的复杂度假定比较和赋值一个元素都只需 $O(1)$。

=== 排序、部分排序和划分

排序、部分排序和选第 `k` 小都要求随机访问迭代器。要按题目给的顺序排序，把比较函数作为最后一个参数。下面先按分数从高到低排，同分再按编号从小到大排。

#block(breakable: false)[
#code-file("/code/stl-library/sort-usage.cpp", title: "排序的常用写法")
]

#block(breakable: false)[
#api(
  [`void sort(l, r)`\ `void sort(l, r, cmp)`\ `void stable_sort(l, r)`\ `void stable_sort(l, r, cmp)`], [默认升序。`stable_sort` 让等价的元素保持输入时的先后顺序，`sort` 不保证这一点。`cmp(a, b)` 为真表示 `a` 应在 `b` 之前], [$O(n log n)$；稳定排序缓冲不足时 $O(n log^2 n)$],
  [`void partial_sort(l, m, r)`\ `void partial_sort(l, m, r, cmp)`], [把应排在最前面的 `k = m - l` 项排好放在 `[l, m)`。后段顺序不定，`m` 可以是 `r`], [$O(n log k)$，$k <= 1$ 时 $O(n)$],
  [`void nth_element(l, m, r)`\ `void nth_element(l, m, r, cmp)`], [`m` 在 `[l, r]` 中。若 `m != r`，`*m` 是整体排序后该处的值，右段没有元素应排在左段任何元素之前。两段内部不保证有序], [平均 $O(n)$],
)
]

#block(breakable: false)[
#code-file("/code/stl-library/algorithm-api.cpp", title: "只输出最小的 k 个数（0 ≤ k ≤ n）", note: [平均 $O(n + k log k)$])
]

=== 按条件分组、在数组上维护堆

只想把满足条件的元素移到前面，用 `partition`。反复取最大值时可以把数组当成堆；下表的堆操作要求随机访问迭代器，并且始终使用同一个比较规则。

#block(breakable: false)[
#code-file("/code/stl-library/heap-algorithm-usage.cpp", title: "划分和堆的常用写法")
]

#api(
  [`It partition(l, r, pred)`\ `bool is_partitioned(l, r, pred)`], [把满足 `pred` 的项移到前面，返回第一个不满足的位置（全满足时为 `r`），不保持相对顺序。后者只判断是否已分好], [$O(n)$],
  [`void make_heap(l, r)`\ `void make_heap(l, r, cmp)`\ `void sort_heap(l, r)`\ `void sort_heap(l, r, cmp)`], [建堆，或把已有的堆按同一规则排序。默认建大根堆，排好后是升序，之后不能再当堆用], [$O(n)$、$O(n log n)$],
  [`void push_heap(l, r)`\ `void push_heap(l, r, cmp)`\ `void pop_heap(l, r)`\ `void pop_heap(l, r, cmp)`], [先在已有堆的末尾放新元素，再用 `push_heap` 恢复堆。`pop_heap` 把非空堆的堆顶换到末尾，但不删除该元素], [$O(log n)$],
  [`bool is_sorted(l, r)`\ `bool is_sorted(l, r, cmp)`], [检查区间是否按比较规则排好。空区间和单元素区间都返回真], [$O(n)$],
)

=== 查找、计数和二分

无序区间也可以查找、计数或逐项比较。排好序后，可以用下一节的二分函数找边界。`[a, b)` 是第二个区间，长度为 $m$。

#block(breakable: false)[
#code-file("/code/stl-library/find-usage.cpp", title: "顺序查找的常用写法")
]

#api(
  [`It find(l, r, x)`\ `It find_if(l, r, pred)`], [返回第一个等于 `x` 或满足条件的位置，找不到时返回 `r`], [$O(n)$],
  [`D count(l, r, x)`\ `D count_if(l, r, pred)`], [等于 `x` 或满足条件的元素个数，空区间返回 0], [$O(n)$],
  [`bool all_of(l, r, pred)`\ `bool any_of(l, r, pred)`\ `bool none_of(l, r, pred)`], [是否全部满足、至少一个满足、全都不满足。空区间依次返回真、假、真], [$O(n)$],
  [`It adjacent_find(l, r)`\ `It adjacent_find(l, r, eq)`\ `It search(l, r, a, b)`\ `It search(l, r, a, b, eq)`], [找第一对相邻相等元素中的前一个，或找第一个与 `[a, b)` 相同的片段。找不到返回 `r`，空模式串返回 `l`。`eq(x, y)` 判断两项相等], [$O(n)$、$O(n m)$],
  [`bool equal(l, r, a)`\ `bool equal(l, r, a, eq)`\ `bool equal(l, r, a, b)`\ `bool equal(l, r, a, b, eq)`], [按 `==` 或 `eq` 逐项比相等。没有 `b` 时第二段至少要有 $n$ 项；给出两个终点时，长度不同就返回假], [$O(n)$ 或 $O(min(n,m))$],
  [`bool lexicographical_compare(l, r, a, b)`\ `bool lexicographical_compare(l, r, a, b, cmp)`], [比字典序。第一对不等价的元素决定大小；一段是另一段的前缀时，短的较小], [$O(min(n,m))$],
  [`It min_element(l, r)`\ `It min_element(l, r, cmp)`\ `It max_element(l, r)`\ `It max_element(l, r, cmp)`], [返回第一个最小值或第一个最大值的位置。空区间返回 `r`，不能解引用], [$O(n)$],
  [`Pair minmax_element(l, r)`\ `Pair minmax_element(l, r, cmp)`], [同时返回第一个最小值和最后一个最大值的位置。空区间返回 `{r, r}`], [$O(n)$],
)

=== 在有序数组中二分

两个边界都是插入位置，不一定指向要找的值。升序是常用的充分条件；只找下界时，只需所有小于目标的项排在其余项之前。下面用位置减 `begin()` 得到从 0 开始的下标。

#block(breakable: false)[
#code-file("/code/stl-library/bounds-usage.cpp", title: "二分的常用写法")
]

#block(breakable: false)[
#api(
  [`It lower_bound(l, r, x)`\ `It lower_bound(l, r, x, cmp)`\ `It upper_bound(l, r, x)`\ `It upper_bound(l, r, x, cmp)`], [升序区间中分别找第一个不小于、大于 `x` 的位置，不存在则返回 `r`。自定义顺序下，下界是首个 `!cmp(elem, x)`，上界是首个 `cmp(x, elem)`], [$O(log n)$ 次比较],
  [`Pair equal_range(l, r, x)`\ `Pair equal_range(l, r, x, cmp)`\ `bool binary_search(l, r, x)`\ `bool binary_search(l, r, x, cmp)`], [同时返回两个边界，或只判断是否存在与 `x` 等价的值。找不到时两端相等，布尔查询返回假], [$O(log n)$ 次比较],
)
]
#tip[二分查找必须和排序用同一种顺序。`v` 按降序排列时，要写 `lower_bound(all(v), x, greater<int>())`，找到的是第一个不大于 `x` 的数。
对 `set`、`map` 求下界时要用成员函数 `s.lower_bound(x)`：它们的迭代器只能一步一步移动，用通用的 `lower_bound` 会变成 $O(n)$。]

=== 去重、删除和排列

`unique` 的判等函数 `eq` 要满足等价关系。`reverse` 和两种排列函数要求双向迭代器，`rotate` 只要求前向迭代器。

#block(breakable: false)[
#code-file("/code/stl-library/reorder-usage.cpp", title: "去重和排列的常用写法")
]

#block(breakable: false)[
#api(
  [`It unique(l, r)`\ `It unique(l, r, eq)`\ `It remove(l, r, x)`\ `It remove_if(l, r, pred)`], [相邻等价的只留第一个、去掉所有 `x`、去掉满足 `pred` 的元素。保留下来的项依序写回开头，返回逻辑终点，容器还没有缩短], [$O(n)$],
  [`void reverse(l, r)`\ `It rotate(l, m, r)`], [反转区间，或把 `[m, r)` 移到前面。`rotate` 返回后半段搬完后的终点：`m == l` 时为 `r`，`m == r` 时为 `l`], [$O(n)$],
  [`bool next_permutation(l, r)`\ `bool next_permutation(l, r, cmp)`\ `bool prev_permutation(l, r)`\ `bool prev_permutation(l, r, cmp)`], [改为下一个或上一个排列。没有下一个时恢复第一个并返回假；没有上一个时恢复最后一个并返回假。空区间也返回假], [$O(n)$],
)
]

#warn[`unique` 只把每个元素和它前面留下的那个元素比较，所以只能去掉*相邻*的重复。对 `{2, 1, 2, 2}` 执行后，前面留下的是 `{2, 1, 2}`，
仍然有两个 2。要去掉所有重复，先排序，再写 `v.erase(unique(all(v)), v.end())`。]

=== 复制、替换与有序区间的合并

两个输入区间的长度分别为 $n$、$m$。写入 `out` 时要有足够多的已有元素，`reserve` 不能代替 `resize`；向空数组追加就用 `back_inserter(v)`。倒着复制时，输入和输出都需要双向迭代器，`e` 是输出终点。除了倒着复制，这张表中返回 `Out` 的函数都返回最后一次写入之后的位置；没有写入时返回传入的起点。

#block(breakable: false)[
#code-file("/code/stl-library/copy-usage.cpp", title: "复制和归并的常用写法")
]

#api(
  [`void fill(l, r, x)`\ `Out fill_n(out, k, x)`], [把区间或从 `out` 开始的 `k` 个位置填为 `x`。`fill_n` 在 `k <= 0` 时不写入], [$O(n)$、$O(k)$],
  [`Out copy(l, r, out)`\ `Out copy_backward(l, r, e)`], [前者向后写，`out` 不能在 `[l, r)` 内。后者向前写到 `e` 之前，返回输出的开头，`e` 不能在 `(l, r]` 内], [$O(n)$],
  [`Out copy_if(l, r, out, pred)`\ `void replace(l, r, x, y)`], [按原顺序复制满足条件的元素，输入输出不能重叠；把区间内的 `x` 全部改为 `y`], [$O(n)$],
  [`Out transform(l, r, out, f)`\ `Out transform(l, r, a, out, op)`], [逐项写出 `f(x)`，或把两段的对应项 `x`、`y` 变成 `op(x, y)`。从 `a` 开始至少有 $n$ 项。`out == l` 时原地修改], [$O(n)$],
  [`Out merge(l, r, a, b, out)`\ `Out merge(l, r, a, b, out, cmp)`], [合并两段按同一规则排好的输入，保留所有重复项。归并和下列集合运算都按比较等价而不是 `==` 匹配，输出不能和输入重叠], [$O(n+m)$],
  [`Out set_union(l, r, a, b, out)`\ `Out set_union(l, r, a, b, out, cmp)`], [求有序区间的并集。值在两段中各有 $u,v$ 份，就输出 $max(u,v)$ 份], [$O(n+m)$],
  [`Out set_intersection(l, r, a, b, out)`\ `Out set_intersection(l, r, a, b, out, cmp)`], [交集输出 $min(u,v)$ 份。两段必须按相同的规则排好], [$O(n+m)$],
  [`Out set_difference(l, r, a, b, out)`\ `Out set_difference(l, r, a, b, out, cmp)`], [从第一段扣掉第二段，输出 $max(u-v,0)$ 份。两段必须按相同的规则排好], [$O(n+m)$],
  [`const T& min(x, y)`\ `const T& min(x, y, cmp)`\ `const T& max(x, y)`\ `const T& max(x, y, cmp)`], [取较小值或较大值，两项等价时返回第一项的引用。有临时参数时用普通变量存结果，以免引用悬空], [$O(1)$],
  [`T min({x, y, z})`\ `T min({x, y, z}, cmp)`\ `T max({x, y, z})`\ `T max({x, y, z}, cmp)`], [从非空初值列表中选出一个值并复制返回，所有项的类型要一致], [按列表长度],
  [`const T& clamp(x, lo, hi)`\ `const T& clamp(x, lo, hi, cmp)`\ `void swap(x, y)`], [把 `x` 限制在闭区间 `[lo, hi]`，要求上界不排在下界之前。返回引用，有临时参数时要复制结果。`swap` 交换两个值], [标量 $O(1)$],
)

== 组合用法：离散化、区间计数、枚举排列 <sec:stl-idioms>

值很大、只关心大小关系时，可以离散化：把出现过的值排序、去重，再用 `lower_bound` 查出每个原值在其中的下标，作为它的新编号。
要统计有多少个数落在闭区间 `[lo, hi]` 内，就在*保留了重复元素*的有序数组上查两个边界，再相减。两种做法都靠二分，
但统计个数时不能用去重后的数组。

#block(breakable: false)[
#code-file("/code/stl-library/idioms-usage.cpp", title: "离散化的常用写法")
]

#code-file("/code/stl-library/idioms-api.cpp", title: "三个可以直接调用的组合用法")
#usage[`ranks({8, -2, 8, 5})` 得到 `{2, 0, 2, 1}`，耗时 $O(n log n)$。`rangeCount({1, 2, 2, 5}, 2, 4)` 得到 2，每次查询 $O(log n)$。
`permutations({1, 1, 2}, visit)` 依次把 112、121、211 三种排列交给 `visit`，生成每一种最多需要 $O(n)$，`visit` 不应修改当前排列。]

== numeric：求和、前缀和与 gcd <sec:stl-numeric>

`init` 决定累加器类型，`op` 是二元运算，`out` 是第一个输出位置。要把 `int` 数组的总和算成 `ll`，只需从 `0LL` 开始；求前缀和却要先把输入元素换成 `ll`。例中的中间和、差、积都应装进 `ll`。

#block(breakable: false)[
#code-file("/code/stl-library/numeric-usage.cpp", title: "数值算法的常用写法")
]

#api(
  [`A accumulate(l, r, init)`\ `A accumulate(l, r, init, op)`], [从左到右累加，`A` 是初值的类型。可用 `op(acc, x)` 代替加法。空区间返回 `init`], [$O(n)$],
  [`void iota(l, r, x)`], [从 `x` 开始依次填入连续的值，每写一项就把当前值加 1，写完最后一项也不能溢出], [$O(n)$],
  [`Out partial_sum(l, r, out)`\ `Out partial_sum(l, r, out, op)`\ `Out adjacent_difference(l, r, out)`\ `Out adjacent_difference(l, r, out, op)`], [写出前缀和或相邻差，首项都照抄。自定运算分别接收（累积值，当前项）、（当前项，前一项）。可原地写，返回输出终点，空输入返回 `out`], [$O(n)$],
  [`A inner_product(l, r, a, init)`\ `A inner_product(l, r, a, init, add, mul)`], [从 `init` 起把对应项先乘后加，第二段从 `a` 起至少有 $n$ 项。`0LL` 不会把两个 `int` 的乘法变宽，至少一个乘数要先转成 `ll`。自定义时用 `add(acc, mul(x, y))`], [$O(n)$],
  [`C gcd(a, b)`\ `C lcm(a, b)`], [参数是 `bool` 以外的整数，结果类型 `C` 是两者的公共类型。最大公约数、最小公倍数都非负；`gcd(0, 0)` 为 0，任一参数为 0 时最小公倍数为 0], [$O(log max(abs(a),abs(b)))$],
  [`T midpoint(a, b)`], [同类型非 `bool` 整数的中点，不先算 `a + b`，不会因加法溢出。和是奇数时向 `a` 取整], [$O(1)$],
)
`gcd` 和 `lcm` 要求两个数的绝对值都能用公共类型表示，`lcm` 的结果也要装得下，所以 `gcd(LLONG_MIN, 0LL)` 这样的调用不行。
`partial_sum` 累加时用的是*输入*元素的类型，而不是输出的类型。

#block(breakable: false)[
#code-file("/code/stl-library/numeric-api.cpp", title: "首项为 0 的 long long 前缀和")
]
#usage[`prefixSums({4, -2, 7})` 得到 `{0, 4, 2, 9}`；下标在 `[1, 3)` 内的元素之和是 `9 - 4 = 5`。]

== cmath：取整、距离和角度 <sec:stl-cmath>

表中的 `F` 表示 `float`、`double` 或 `long double`，这里的 `x`、`y`、`z` 都取同一浮点类型。除整数绝对值、转成整数和返回布尔值的函数外，结果仍是浮点数。三角函数的角度单位都是弧度，圆周率可以用 `numbers::pi_v<long double>`（C++20）。

#block(breakable: false)[
#code-file("/code/stl-library/cmath-usage.cpp", title: "取整和开方的常用写法")
]

#api(
  [`I abs(i)`\ `F abs(x)`\ `F fabs(x)`], [`i` 是有符号整数（`int`、`long` 或 `ll`），整数绝对值必须装得下。浮点绝对值保持原浮点类型], [$O(1)$],
  [`F floor(x)`\ `F ceil(x)`\ `F trunc(x)`], [向下、向上、向零取整，返回的仍是浮点数。`floor(-1.2)` 是 −2，`trunc(-1.2)` 是 −1], [$O(1)$],
  [`F round(x)`\ `ll llround(x)`], [取最近整数，正好一半时向远离 0 的方向取整。`llround` 的结果要在 `ll` 范围内], [$O(1)$],
  [`F sqrt(x)`\ `long double sqrtl(x)`\ `F cbrt(x)`\ `F hypot(x, y)`\ `F hypot(x, y, z)`], [平方根要求非负，立方根可以对负数求。`hypot` 求二维或三维向量的长度，避免先平方造成不必要的溢出], [$O(1)$],
  [`F pow(x, y)`\ `F exp(x)`], [计算 $x^y$、$e^x$。`pow` 不能用非整数指数给有限负数开方；开立方用 `cbrt`。整数幂和模幂不要用 `pow`], [$O(1)$],
  [`F log(x)`\ `F log2(x)`\ `F log10(x)`], [以 $e$、2、10 为底的对数，实数计算要求 $x > 0$], [$O(1)$],
  [`F sin(x)`\ `F cos(x)`\ `F tan(x)`], [正弦、余弦、正切。接近 $pi \/ 2$ 的奇数倍时，正切对角度误差很敏感], [$O(1)$],
  [`F asin(x)`\ `F acos(x)`\ `F atan(x)`\ `F atan2(y, x)`], [前两者的自变量在 $[-1, 1]$ 内。`atan2` 的纵坐标在前，考虑象限，结果在 $[-pi, pi]$ 内], [$O(1)$],
  [`F log1p(x)`\ `F expm1(x)`], [分别求 $ln(1+x)$（$x > -1$）和 $e^x-1$。当 $x$ 接近 0 时比自己先加或减 1 更准确], [$O(1)$],
  [`F fmod(x, y)`\ `bool isfinite(x)`\ `bool isnan(x)`], [浮点余数与 `x` 同号，要求 `y != 0`；判断是否有限，或是否为 NaN], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-library/cmath-api.cpp", title: "整数平方根，保证 r² ≤ n < (r+1)²")
]
#warn[浮点数转成整数时向零截断。截断后的值装不下，或者原来是 NaN、无穷大时，结果没有定义。整数转成浮点数也可能丢掉低位：
例如一个比完全平方数小 1 的大整数，`sqrt` 可能被舍入成那个完全平方数的平方根，所以开方后要像上面的代码一样用整数修正。]

== cstring 和 cctype：字节与字符 <sec:stl-cstring>

以 `mem` 开头的函数，长度参数都是*字节数*。以 `str` 开头的函数处理以 `\0` 结尾的 C 风格字符串，遇到第一个 `\0` 就停止。
下表中 `dst` 必须有足够的空间，`src` 中要读的字节也必须都存在。

#block(breakable: false)[
#code-file("/code/stl-library/cstring-usage.cpp", title: "字节和字符的常用写法")
]

#api(
  [`void* memset(dst, x, n)`\ `void* memcpy(dst, src, n)`\ `void* memmove(dst, src, n)`], [均返回 `dst`。第一种把 `n` 个字节各设成 `x` 的低 8 位，不是给每个整数赋值。后两种复制 `n` 字节，重叠时只能用 `memmove`。不能这样复制 `string` 等对象], [$O(n)$],
  [`int memcmp(a, b, n)`], [比较前 `n` 个字节，把字节视作无符号数。只能看返回值是负数、零还是正数。按字节比较的大小，一般和把数组里的整数逐个比较的大小不同], [$O(n)$],
  [`size_t strlen(s)`\ `int strcmp(s, t)`], [从 `s` 到第一个空字符之前的字节数；按字节比较两个串的字典序，只看正负或零], [$O(n)$、$O(min(n,m))$],
  [`char* strcpy(dst, src)`], [把 `src` 连同终止符复制到 `dst`，两者不能重叠。返回 `dst`], [按源串长度],
  [`char* strchr(s, c)`\ `const char* strchr(cs, c)`\ `char* strstr(s, t)`\ `const char* strstr(cs, t)`], [`s` 是可写的 `char*`，`cs`、模式串 `t` 是 `const char*`。找字符或子串首次出现的位置，找不到返回 `nullptr`。空模式串匹配开头，可用 `strchr` 找终止符], [字符 $O(n)$，子串 $O(n m)$],
  [`int isdigit(c)`\ `int isalpha(c)`\ `int isalnum(c)`\ `int isspace(c)`], [判断数字、字母、字母或数字、空白。`c` 是 `int`，只能传 `EOF` 或 `unsigned char` 可表示的值。返回非零才表示真，不保证为 1], [$O(1)$],
  [`int islower(c)`\ `int isupper(c)`\ `int tolower(c)`\ `int toupper(c)`], [前两种判断大小写，后两种转为小写、大写。无需转换时原样返回。参数的范围同上], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-library/cstring-api.cpp", title: "统计数字字符，移动有重叠的字节区间")
]
#usage[`countDigits("A9-2")` 返回 2。执行 `char s[] = "abcde"; dropPrefix(s, 2);` 后，`s` 变成 `"cde"`。源和目标在同一个数组里，
有重叠，所以要用 `memmove`，并且把末尾的 `\0` 一起移过去。]
#warn[字符分类和大小写转换函数的参数只能是 `EOF` 或 `unsigned char` 范围内的值。参数是 `char` 时，先转成 `unsigned char`；
用 `getchar()` 读入时，用 `int` 保存结果，才能区分 `EOF`。这些函数不认识 UTF-8 编码的汉字。]

== 字符串与数值转换 <sec:stl-convert>

若数字后面可能跟单位，用 `size_t` 记下第一个未读字符的位置。多个字段共享一行时，先用 `getline` 读完整行，再建字符串流。

#block(breakable: false)[
#code-file("/code/stl-library/convert-usage.cpp", title: "转换和字符串流的常用写法")
]

#api(
  [`int stoi(s)`\ `int stoi(s, pos)`\ `int stoi(s, pos, base)`\ `ll stoll(s)`\ `ll stoll(s, pos)`\ `ll stoll(s, pos, base)`], [跳过前导空白，读可选正负号及数字。`pos` 传 `size_t` 变量的地址或 `nullptr`，`base` 默认 10。例如 `stoi("1f", nullptr, 16)` 返回 31], [$O(n)$],
  [`double stod(s)`\ `double stod(s, pos)`], [读取浮点数，`pos` 的含义同上。这三种转换都允许后缀；无法转换任何前缀时抛 `invalid_argument`，越界时抛 `out_of_range`], [$O(n)$],
  [`string to_string(x)`], [把整数变成十进制字符串，负数带负号。浮点数要自己控制小数位数时用流], [按输出长度],
  [`istringstream in(s);`\ `istream& in >> x`\ `istream& getline(in, t)`\ `istream& getline(in, t, c)`], [从 `s` 开始读取。`>>` 跳过开头的空白（默认设置）。`getline` 默认以换行为界，读掉分隔符但不写入 `t`。把读操作放进循环条件即可检查是否成功], [构造时按串长；读取时按读取长度],
  [`stringstream ss(s);`\ `void ss.clear()`\ `void ss.str(t)`], [用另一段文本重新开始读：先清除结束或失败状态，再换成 `t`。只换字符串不会清除读取失败的状态], [构造和重设字符串按串长],
  [`ostringstream out;`\ `ostream& out << x`\ `string out.str()`], [像向 `cout` 输出一样拼字符串，再用 `str()` 取得副本。`stringstream` 的读写两端都能用], [按写入或复制长度],
)
#block(breakable: false)[
#code-file("/code/stl-library/convert-api.cpp", title: "严格地读入一个十进制 long long")
]
#usage[`stoi("12kg")` 返回 12，而 `parseDecimal("12kg")` 返回 `nullopt`。`base` 可以是 2 到 36；写 0 时自动识别：
以 `0x` 或 `0X` 后接十六进制数字时按十六进制；其余以 `0` 开头按八进制，否则按十进制。]

== GCC 内建函数和 C++20 的 bit <sec:stl-bit>

这些函数处理的是一个完整的整数的二进制位。下表以 32 位的 `unsigned int u` 和 64 位的 `unsigned long long v` 为例，
所有操作都是 $O(1)$。GCC 内建函数的 `ll` 后缀指定 64 位宽度，尤其是数前导零时不要省略。标准库的位函数按无符号实参类型确定位宽。

#block(breakable: false)[
#code-file("/code/stl-library/bit-usage.cpp", title: "位运算的常用写法")
]

#api(
  [`int __builtin_popcount(u)`\ `int __builtin_popcountll(v)`], [数 1 的个数。参数为 0 时返回 0], [$O(1)$],
  [`int __builtin_ctz(u)`\ `int __builtin_ctzll(v)`\ `int __builtin_clz(u)`\ `int __builtin_clzll(v)`], [数低位、高位连续的 0。`ctz` 也是最低的 1 所在的下标。参数为 0 时结果没有定义], [$O(1)$],
  [`unsigned __lg(u)`\ `ull __lg(v)`], [libstdc++ 的函数，返回最高的 1 所在的下标。只对正数使用，返回类型随参数类型], [$O(1)$],
  [`int popcount(v)`\ `int countr_zero(v)`\ `int countl_zero(v)`], [标准函数接受无符号整数，返回 1 的个数、低位和高位连续的 0 的个数。参数为 0 时依次得到 0、类型位数、类型位数], [$O(1)$],
  [`int bit_width(v)`\ `bool has_single_bit(v)`], [表示这个数需要几位、是否为 2 的幂。参数为 0 时分别得到 0 和假], [$O(1)$],
  [`U bit_floor(v)`\ `U bit_ceil(v)`], [向下或向上取最近的 2 的幂，`U` 就是参数的无符号类型。参数为 0 时得到 0 或 1；上取整的结果必须装得下], [$O(1)$],
  [`U rotl(v, k)`\ `U rotr(v, k)`], [循环左移、右移，移出的位从另一端补回。`k` 是 `int`，负数表示反方向旋转], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-library/bit-api.cpp", title: "只访问掩码中为 1 的位", note: [每个 1 访问一次])
]
#usage[`setBits(40)` 得到 `{3, 5}`。要得到第 40 位为 1 的掩码，写 `1ULL << 40`；写成 `1 << 40` 时，`1` 是 `int`，移位结果没有定义。
普通移位的位数必须非负，并且小于左操作数经整数提升后的位数。]

== random 与 chrono：随机数和计时 <sec:stl-random>

随机数引擎要在循环外面创建一次，不要每次用时都新建。对拍时固定种子，出错的数据才能重现。测量耗时要用 `steady_clock`，
它不会因为系统调整时间而倒退。表中的 `Clock` 是 `chrono::steady_clock`，`Ms` 是 `chrono::milliseconds`。

#block(breakable: false)[
#code-file("/code/stl-library/random-usage.cpp", title: "随机数和计时的常用写法")
]

#api(
  [`mt19937 g(seed);`\ `mt19937_64 h(seed);`\ `mt19937::result_type g()`\ `mt19937_64::result_type h()`], [用整数种子初始化引擎；每次调用分别产生 32 位、64 位随机值。相同引擎、相同种子产生相同序列], [每次均摊 $O(1)$],
  [`Die pick(a, b);`\ `int pick(g)`], [`Die` 是 `uniform_int_distribution<int>`。在闭区间 `[a, b]` 均匀取一个整数，要求 `a <= b`。区间类型换成 `ll` 就用 `uniform_int_distribution<ll>`], [期望 $O(1)$],
  [`Real sample(a, b);`\ `double sample(g)`], [`Real` 是 `uniform_real_distribution<double>`。在 `[a, b)` 上抽取实数，要求 `a < b` 且差不超过 `double` 的最大值。标准规定不含 `b`，但实际浮点缩放可能把结果舍入到 `b`], [$O(1)$],
  [`void shuffle(l, r, g)`], [随机打乱 `[l, r)`，每种排列等概率，要求随机访问迭代器且元素可交换。空区间不变], [$O(n)$],
  [`Clock::time_point Clock::now()`\ `Ms duration_cast<Ms>(dt)`\ `Ms::rep ms.count()`], [取单调时钟当前时刻。两个时刻相减得到时长 `dt`，转为整毫秒 `ms` 后取出计数，不足一毫秒向零截断], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-library/random-api.cpp", title: "不放回地抽取 k 个编号（0 ≤ k ≤ n）", note: [期望时间 $O(n)$，空间 $O(n)$])
]
#usage[执行 `mt19937 g(42); auto v = sampleIds(5, 3, g);` 后，`v` 中是三个不同的编号，都在 0 到 4 之间。计时方法见本节开头的常用写法。]

== pb_ds：排名树、哈希表和可并堆 <tpl:pbds>

GCC 的 pb_ds 提供标准库以外的容器和查询。主模板的 `<bits/stdc++.h>` 不包含它们，要把下面的 `#include` 一起抄上。
如果需要一边插入、删除，一边查询「有多少个数比 `x` 小」或「第 $k$ 小的数是多少」，就用下面这棵能求排名的平衡树。先抄本节的 `ordered_set`、`Counts` 和 `MeldHeap` 类型定义，再把常用写法放进函数里。重复值用不同编号区分，不要把比较器换成 `less_equal`，那样不满足严格弱序。

#block(breakable: false)[
#code-file("/code/stl-library/pbds-usage.cpp", title: "排名树与可并堆的常用写法")
]

#block(breakable: false)[
#code-file("/code/stl-library/pbds.cpp", prefix: "pbds", title: "支持排名的有序集合")
]
#api(
  [`ordered_set<T> s;`\ `pair<It, bool> s.insert(x)`\ `bool s.erase(x)`], [建空排名树。插入返回位置和是否真的插入；按键删除返回是否删到。单纯用值作键不会保留重复项], [建空树 $O(1)$，增删 $O(log n)$],
  [`size_t s.order_of_key(x)`\ `It s.find_by_order(k)`], [严格小于 `x` 的元素个数；下标为 `k` 的元素的位置。下标从 0 开始，`k >= s.size()` 时返回 `s.end()`], [$O(log n)$],
  [`Counts cnt;`\ `int& cnt[x]`\ `Point cnt.find(x)`\ `bool cnt.erase(x)`], [`Counts` 是下方的整数哈希表。`[]` 在键不存在时插入 0；查找返回位置，找不到返回 `end()`；按键删除返回是否删到。`Point` 是 `Counts::point_iterator`], [通常均摊 $O(1)$；查询最坏 $O(n)$，扩缩容时最坏 $O(n^2)$],
  [`MeldHeap a, b;`\ `Handle a.push(x)`\ `const int& a.top()`\ `void a.pop()`], [配对堆默认取最大值。插入返回指向新元素的句柄（`MeldHeap::point_iterator`）；读取、删除堆顶都要求非空], [插入和读取 $O(1)$，删除均摊 $O(log n)$],
  [`void a.join(b)`\ `bool a.empty()`], [把同类型的 `b` 合进 `a`，之后 `b` 为空。不要调用 `a.join(a)`。`empty` 判断是否为空], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-library/pbds-api.cpp", title: "哈希表 gp_hash_table 与可合并的大根堆")
]
#usage[执行 `Counts cnt; ++cnt[7];` 后，键 7 的计数是 1。`MeldHeap a, b;` 放入元素后，`meldMax(a, b)` 返回合并后的最大值，两个堆都为空时返回 `nullopt`。
配对堆的类型要写全 `__gnu_pbds::priority_queue`，否则会和标准库的 `priority_queue` 混淆。整数键需要防构造数据时，
把 @tpl:chash 的 `SafeHash` 作为 `gp_hash_table` 的第三个模板参数。]

== rope：共享结点的可持久化序列 <tpl:rope>

如果要按位置插入或删除一整段，或者改完数组还要查询旧版本，可以用 GCC 的 `__gnu_cxx::rope<T>`。它用一棵按需重新平衡的二叉树表示序列：叶子存放一段连续的元素，内部结点记录长度。复制一个 rope 只复制根指针，用时 $O(1)$，两份序列共享整棵树。修改时不会改写共享的结点，所以旧版本仍然有效。主模板的 `<bits/stdc++.h>` 不包含 `<ext/rope>`，要把下面代码开头的 `#include` 和 `using` 一起抄上。`crope` 就是 `rope<char>`。

#code-file("/code/stl-library/rope-usage.cpp", title: "插入和截取、区间翻转与保留数组版本")
#usage[`ropeUsage()` 输出 `e dae 3 10 20`。翻转左闭右开的 $[l,r)$ 时，要事先备好同一序列的逆序副本，正序中的这一段对应逆序副本中的 $[n-r,n-l)$。把两段互换以后，两棵树仍然互为逆序，可以继续翻转别的区间。如果还要插入或删除，逆序副本的对应位置也要同步修改，插入的片段要倒过来。]

下表用 `R` 表示 `rope<T>`，`S` 表示 `size_t`，`P` 表示 `const T*`，`C` 表示 `const R&`。构造函数里的 `A` 是 `R::allocator_type`，`D` 是 `const A&`，分配器通常不用填。`I` 是 `R::const_iterator`，`J` 是 `R::iterator`。位置从 0 开始；`p` 是起点，`k` 是长度，不是右端点。表中的 $h$ 是树高，树平衡时为 $O(log n)$。

#api(
  [`R(D a = A())`\ `R(T x, D a = A())`\ `R(C t, D a = A())`], [分别构造空序列、单元素序列和共享结点的副本], [$O(1)$],
  [`R(P s, D a = A())`\ `R(P s, S k, D a = A())`\ `R(P f, P e, D a = A())`], [复制以零结尾的数组、从 `s` 起的 $k$ 项或指针区间 $[f,e)$ 中的元素。整数数组中间可能有 0，所以要传长度或两个指针], [$O(k)$，$k$ 为复制项数],
  [`R(S k, T x, D a = A())`], [构造由 $k$ 个 `x` 组成的序列。$k$ 要大于 0，空序列用 `R()` 构造], [$O(log k)$ 次拼接],
  [`R(const I& f, const I& e, D a = A())`\ `R(const J& f, const J& e, D a = A())`], [截取同一棵树上迭代器区间 $[f,e)$ 的子序列。只能传 rope 自己的迭代器，不能传别的容器的], [同 `substr`],
  [`R& operator=(C t)`\ `S size() const`\ `bool empty() const`], [赋值后与 `t` 共享结点。`size` 返回长度，`empty` 判断是否为空], [$O(1)$；回收旧树的时间另算],
  [`T operator[](S p) const`\ `T at(S p) const`\ `T front() const`\ `T back() const`], [按下标取值，要求 $p<n$。`front`、`back` 要求序列非空], [$O(h)$],
  [`I begin() const`\ `I end() const`\ `I begin()`\ `I end()`], [返回首位置和尾后位置。即使对象不是 const，得到的也是只读迭代器。迭代器会记住当前所在的叶子，所以顺序遍历很快], [取端点 $O(1)$；走到下一个叶子至多 $O(h)$],
  [`J mutable_begin()`\ `J mutable_end()`], [返回可写迭代器。取首位置可能要从根走到第一个叶子，尾后位置不用查找], [首位置 $O(h)$，尾后 $O(1)$],
  [`R substr(S p, S k = 1) const`\ `R substr(I f, I e) const`\ `R substr(J f, J e) const`\ `R substr(I f)`\ `R substr(J f) const`], [截取 $[p,p+k)$ 或 $[f,e)$，返回一棵新树。只给一个位置时只取一项，不是取到末尾。只传一个可写迭代器时写 `as_const(r).substr(f)`，否则两个重载会有歧义], [通常 $O(h)$],
)

截取时只需沿两条边界向下走，中间完整的子树直接共享。下表是按位置编辑的函数，给出的是没有触发重建时的常见开销。如果拼接触发了重新平衡，或者删除后要回收不再共享的结点，一次操作也可能用到线性时间。
#api(
  [`void insert(S p)`\ `void insert(S p, T x)`\ `void insert(S p, C t)`\ `void insert(S p, S k, T x)`], [在 `p` 之前插入一个 `T()`、一个 `x`、整棵 `t` 或 $k$ 个 `x`。允许 `p == size()`，这时插在末尾。重复次数要大于 0], [通常 $O(h)$；重复元素建树的时间另算],
  [`void insert(S p, P s)`\ `void insert(S p, P s, S k)`\ `void insert(S p, P f, P e)`\ `void insert(S p, const I& f, const I& e)`\ `void insert(S p, const J& f, const J& e)`], [插入以零结尾的数组、从 `s` 起的 $k$ 项或一个半开区间。指针指向的元素要复制一份，树的迭代器区间可以直接共享], [通常 $O(h)$；指针另加 $O(k)$],
  [`void erase(S p, S k)`\ `void replace(S p, T x)`\ `R::reference mutable_reference_at(S p)`], [`erase` 从 `p` 起删除 $k$ 项。后两个函数改写已有的一项：写 `replace(p, x)` 或 `mutable_reference_at(p) = x`；后者返回一个可以赋值的代理对象，不是 `T&`], [通常 $O(h)$；取代理 $O(1)$],
  [`void replace(S p, C t)`\ `void replace(S p, S k, C t)`\ `void replace(S p, S k, T x)`], [把一项或 $k$ 项换成整棵 `t`。最后一种把 $k$ 项换成一个 `x`，不是填入 $k$ 个 `x`], [通常 $O(h)$],
  [`void replace(S p, P s)`\ `void replace(S p, S k, P s)`\ `void replace(S p, P s, S m)`\ `void replace(S p, S k, P s, S m)`], [把一项或 $k$ 项换成以零结尾的数组，或换成从 `s` 起的 $m$ 项], [通常 $O(h+m)$，$m$ 为输入长度],
  [`void replace(S p, P f, P e)`\ `void replace(S p, S k, P f, P e)`\ `void replace(S p, const I& f, const I& e)`\ `void replace(S p, S k, const I& f, const I& e)`\ `void replace(S p, const J& f, const J& e)`\ `void replace(S p, S k, const J& f, const J& e)`], [把一项或 $k$ 项换成区间 $[f,e)$。用迭代器时，两个端点必须来自同一棵树], [通常 $O(h)$；传指针时另加复制的时间],
  [`R& append()`\ `R& append(T x)`\ `R& append(C t)`\ `R& append(S k, T x)`\ `void push_back(T x)`], [在末尾追加元素或整棵树。不传参数时追加一个 `T()`。重复次数要大于 0。`append` 返回自身的引用], [通常 $O(1)$；重复元素建树的时间另算],
  [`R& append(P s)`\ `R& append(P s, S k)`\ `R& append(P f, P e)`\ `R& append(I f, I e)`], [在末尾追加以零结尾的数组、从 `s` 起的 $k$ 项或一个半开区间], [指针 $O(k)$；迭代器通常 $O(h)$],
  [`R operator+(C a, C b)`\ `R operator+(C a, T x)`\ `R operator+(C a, P s)`\ `R& operator+=(R& a, C b)`\ `R& operator+=(R& a, T x)`\ `R& operator+=(R& a, P s)`], [左操作数必须是 rope。`+` 返回新树，`+=` 修改左边的树并返回它。传指针时，数组要以零结尾], [通常 $O(1)$；传指针时另加复制的时间],
)
其余成员：两端的增删、查找、复制到数组、逆序遍历、比较和输出。
#api(
  [`void push_front(T x)`\ `void pop_front()`\ `void pop_back()`\ `void clear()`], [在开头插入一项；删去首项或末项，要求序列非空；清空序列], [通常 $O(h)$；清空另加回收的时间],
  [`void swap(R& t)`\ `S length() const`\ `void balance()`], [交换两个 rope 的内容；`length` 与 `size` 相同；`balance` 把树重建成平衡的，要求序列非空], [交换 $O(1)$；重建 $O(n)$],
  [`S find(T x, S p = 0) const`\ `S find(P s, S p = 0) const`], [从位置 `p` 起找第一个 `x`，或以零结尾的片段 `s` 第一次出现的位置。找不到时返回 `R::npos`], [找一项 $O(n)$；找片段最坏 $O(n m)$，$m$ 为片段长度],
  [`void copy(T* b) const`\ `S copy(S p, S k, T* b) const`], [把全部元素，或从 `p` 起的 $k$ 项复制到数组 `b`。第二种超出末尾时只复制到末尾，返回实际复制的项数。参数顺序与 `string::copy` 不同], [$O(h + k)$],
  [`R::const_reverse_iterator rbegin() const`\ `R::const_reverse_iterator rend() const`], [逆序遍历的首位置和尾后位置], [同 `begin`、`end`],
  [`int compare(C t) const`\ `bool operator==(C a, C b)`\ `bool operator<(C a, C b)`], [按字典序比较。`compare` 返回负数、0 或正数；`!=`、`>`、`<=`、`>=` 也都有], [$O(n)$],
  [`ostream& operator<<(ostream& o, const crope& r)`], [逐个字符输出，`crope` 可以直接写 `cout << s`], [$O(n)$],
)

#warn[`rope` 不在 `std` 里。`operator[]` 和 `at` 都按值返回：元素是整数或字符时，`r[i] = x` 编译不过；元素是结构体时虽然能编译，改的却只是一个临时副本。`at` 也不检查越界，位置超过 `size()` 时不会抛异常。有的版本用 0 个重复元素建树时不初始化根指针，建空序列要用无参构造函数；对空序列调用 `balance()` 也会访问空指针。传指针和长度时，如果长度是常量 0，要写成 `size_t{0}`：单写 `0` 也能转换成指针，会和传两个指针的重载混淆。修改之后要重新取迭代器。每个结点都带指针和引用计数，常数和内存开销都比数组大；如果只按下标读写，也不需要旧版本，就用 `vector`。]
