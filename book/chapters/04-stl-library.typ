#import "../theme/theme.typ": *
#let api = ftable.with(columns: (2.3fr, 3fr, 1fr), header: ([调用], [结果与前提], [时间]))

= 算法与库函数手册 <sec:stl-library>

== algorithm：排序、查找和排列 <sec:stl-algorithm>

下表的 `l`、`r` 是同一序列的迭代器，范围是左闭右开区间 `[l, r)`，长度为 $n$。`all(v)` 是主模板里的 `v.begin(), v.end()`。`pred` 对一项返回真假；`cmp(a, b)` 表示 `a` 应排在 `b` 之前，比较必须构成严格弱序：不能把相等当作小于，先后关系和等价关系都要有传递性。除非另有说明，按比较、赋值各耗时 $O(1)$ 计算。

=== 全排、只排前几项、按条件分开

#api(
  [`sort(l, r)`、`sort(l, r, cmp)`], [默认升序，可自定顺序；键相等的项不保证保持原顺序。须能随机访问], [$O(n log n)$],
  [`stable_sort(l, r, cmp)`], [稳定排序：比较器认为相等的项保持输入顺序，也要求随机访问], [辅助空间足够时 $O(n log n)$，否则 $O(n log^2 n)$],
  [`partial_sort(l, m, r)`], [令 `k = m-l`。排好最小的 `k` 项，其余顺序任意；须能随机访问], [$O(n log(k+1))$（$k>0$）],
  [`nth_element(l, m, r)`], [`m` 在范围内时，`*m` 是全排后该位置的数，左边任一项不大于右边任一项，两侧内部不保证有序；须能随机访问], [平均 $O(n)$],
  [`partition(l, r, pred)`、`is_partitioned(l, r, pred)`], [前者把满足条件的移到前面，返回首个不满足的位置，不保序；后者验证是否已这样分好], [$O(n)$],
  [`make_heap(l, r)`、`sort_heap(l, r)`], [在随机访问区间建大根堆；后者把已有的大根堆变成升序数组，不再保证堆序], [$O(n)$、$O(n log n)$],
  [`push_heap(l, r)`、`pop_heap(l, r)`], [先在堆尾添一项，再用前者恢复堆序；后者要求非空堆，把堆顶放到末项但不删，余下仍是堆], [$O(log n)$],
  [`is_sorted(l, r)`], [验证是否非降，包括空区间和只有一项的区间], [$O(n)$],
)
#code-file("/code/stl-library/algorithm-api.cpp", title: "只输出最小的 k 项（0 ≤ k ≤ n）", note: [平均 $O(n+k log(k+1))$])

=== 找位置、计数和二分

#api(
  [`find(l, r, x)`、`find_if(l, r, pred)`], [找首个等于 `x` 或满足条件的位置；找不到返回 `r`], [$O(n)$],
  [`count(l, r, x)`、`count_if(l, r, pred)`], [数等于 `x` 或满足条件的项，不要求排序], [$O(n)$],
  [`all_of(l, r, pred)`、`any_of(l, r, pred)`、`none_of(l, r, pred)`], [是否全部、至少一项、没有一项满足条件；空区间依次为真、假、真], [$O(n)$],
  [`adjacent_find(l, r)`、`search(l, r, a, b)`], [找首对相邻相等项的第一项、首个与 `[a, b)` 相同的子段。找不到都返回 `r`；空模式匹配在 `l`], [$O(n)$、$O(n m+1)$],
  [`equal(l, r, a, b)`、`lexicographical_compare(l, r, a, b)`], [判断两段是否逐项相等；或判断前一段在字典序中是否更小。两段可不同长], [$O(min(n,m)+1)$],
  [`min_element(l, r)`、`max_element(l, r)`], [返回第一个最小或最大项的位置；空区间返回 `r`，不可解引用], [$O(n)$],
  [`minmax_element(l, r)`], [同时取首个最小和最后一个最大的位置；空区间返回 `{r, r}`], [$O(n)$],
  [`lower_bound(l, r, x)`、`upper_bound(l, r, x)`], [非降序列中首个 $>= x$ 或 $> x$ 的位置，找不到返回 `r`], [$O(log n)$ 次比较],
  [`equal_range(l, r, x)`、`binary_search(l, r, x)`], [非降序列中所有 `x` 的迭代器区间；后者只返回有无], [$O(log n)$ 次比较],
)
#tip[以上二分按排序时的顺序查。若 `v` 降序排列，写 `lower_bound(all(v), x, greater<int>())`，找的是首个不大于 `x` 的数。非随机访问迭代器虽只比较对数次，移动可能需 $O(n)$；有序集合查边界用成员函数。]

=== 搬移、去重、归并和排列

若 `out` 指向已有数组，须备好足够的可写位置；`reserve` 只留容量，没有建立元素。要向空 `vector` 连续追加，用 `back_inserter(v)`。下表两个输入区间的长度分别为 $n$、$m$。

#api(
  [`unique(l, r)`、`remove(l, r, x)`、`remove_if(l, r, pred)`], [分别压掉相邻的重复项、删除等于 `x` 的项、删除满足条件的项。保留项相对次序不变，返回逻辑新末尾，不改容器长度], [$O(n)$],
  [`reverse(l, r)`、`rotate(l, m, r)`], [反转；或把 `[m, r)` 转到前面。旋转返回两段的新分界：从 `l` 向后走原右段的长度，不要求随机访问], [$O(n)$],
  [`next_permutation(l, r)`、`prev_permutation(l, r)`], [改成字典序下一种或上一种，成功返回真；到头则回到最小或最大排列并返回假], [$O(n)$],
  [`fill(l, r, x)`、`fill_n(l, k, x)`], [向区间或从 `l` 起的 `k` 个可写位置填 `x`], [$O(n)$、$O(k)$],
  [`copy(l, r, out)`、`copy_backward(l, r, end)`], [前者从左向右写，`out` 不在 `[l, r)` 内；后者从右向左写到 `end` 之前，`end` 不在 `(l, r]` 内], [$O(n)$],
  [`copy_if(l, r, out, pred)`、`replace(l, r, x, y)`], [按原顺序复制满足条件的项（输入输出不重叠），或在原区间把所有 `x` 改为 `y`], [$O(n)$],
  [`transform(l, r, out, f)`], [把每项的 `f(x)` 写入对应位置，可令 `out == l` 就地改], [$O(n)$],
  [`merge(l, r, a, b, out)`], [归并两段已升序的区间，重复项全部保留。输出不得与输入重叠], [$O(n+m)$],
  [`set_union(l, r, a, b, out)`、`set_intersection(l, r, a, b, out)`、`set_difference(l, r, a, b, out)`], [两段须已升序，输出不得重叠。某值各出现 $u,v$ 次，并、交、差分别输出 $max(u,v)$、$min(u,v)$、$max(u-v,0)$ 次], [$O(n+m)$],
  [`min(x, y)`、`max(x, y)`、`clamp(x, lo, hi)`、`swap(x, y)`], [取小、取大、限制在闭区间、交换。`clamp` 要求 `lo <= hi`；以值接收结果，别引用临时量], [$O(1)$],
)
#warn[`unique` 只和前一个保留下来的值比较。`{2, 1, 2, 2}` 压完前缀是 `{2, 1, 2}`，两个 2 仍在；要全局去重，先排序，再写 `v.erase(unique(all(v)), v.end())`。]

== 组合用法：离散化、区间计数、全排列 <sec:stl-idioms>

值域很大，只关心相对大小时，先把所有出现过的值排序去重，再用下界查每个原值的下标。若要统计取值在闭区间内的项数，则在*保留重复项*的有序数组上查两个边界。两者都用二分，不能把去重后的数组拿来统计出现次数。

#code-file("/code/stl-library/idioms-api.cpp", title: "三个可直接调用的组合")
#usage[`ranks({8, -2, 8, 5})` 得 `{2, 0, 2, 1}`，耗时 $O(n log n)$；`rangeCount({1, 2, 2, 5}, 2, 4)` 得 2，查询耗时 $O(log n)$。`permutations({1, 1, 2}, visit)` 依次把 112、121、211 三种排列交给只读的 `visit`，每种至多用 $O(n)$ 生成。]

== numeric：求和、前缀与数论 <sec:stl-numeric>

#api(
  [`accumulate(l, r, 0LL)`], [从左到右加，空区间返回初值。累加器的类型由初值决定；写 `0` 就用 `int`，最后赋给 `ll` 也救不回溢出], [$O(n)$],
  [`iota(l, r, x)`], [填入 `x, x+1, ...`，每次递增后的值都须可表示], [$O(n)$],
  [`partial_sum(l, r, out)`、`adjacent_difference(l, r, out)`], [分别写前缀和、相邻差；两者的第一项都照抄。输入输出可同起点], [$O(n)$],
  [`inner_product(l, r, a, 0LL)`], [与从 `a` 开始的至少 $n$ 项求点积；先算乘积再加，两个 `int` 仍先相乘，可先把一个输入序列存成 `ll`], [$O(n)$],
  [`gcd(a, b)`、`lcm(a, b)`], [取非负的最大公约数、最小公倍数。`gcd(0,0)` 为 0；只要一项是 0，`lcm` 为 0], [常用实现 $O(log(M+2))$],
  [`midpoint(a, b)`], [整数中点，不会因先求和而溢出。恰好在两整数中间时向第一个参数靠], [$O(1)$],
)
$M$ 是两数绝对值的最大值。`gcd` 和 `lcm` 要求两数的绝对值能用公共类型表示，`lcm` 的结果也要装得下；例如 `gcd(LLONG_MIN, 0LL)` 不能用。`partial_sum` 的累加器与输入元素同类型，不是输出类型。

#code-file("/code/stl-library/numeric-api.cpp", title: "以 0 为首项的宽整数前缀和")
#usage[`prefixSums({4, -2, 7})` 得到 `{0, 4, 2, 9}`；下标在 `[1, 3)` 的和为 `9 - 4 = 5`。]

== cmath：取整、距离和角度 <sec:stl-cmath>

下表每项都是一次定长数值库调用；复杂度栏中的「一次」不表示各种函数一样快，也不是精确整数运算的保证。三角函数的角度单位都是弧度，圆周率可取 `numbers::pi_v<long double>`。

#api(
  [`abs(x)`、`fabs(x)`], [取绝对值，前者按参数类型选重载，后者返回浮点值。最小负整数的正值若装不下，不能用整数 `abs`], [一次],
  [`floor(x)`、`ceil(x)`、`trunc(x)`], [向下、向上、向零取整，返回浮点数。`floor(-1.2)` 为 −2，`trunc(-1.2)` 为 −1], [各一次],
  [`round(x)`、`llround(x)`], [取最近整数，恰好一半时远离零；前者返回浮点，后者返回 `long long`，结果须可表示], [各一次],
  [`sqrt(x)`、`cbrt(x)`、`hypot(x, y)`], [平方根（$x>=0$）、立方根（可负）、直角边求斜边。`hypot` 避免直接算平方和时中间溢出], [各一次],
  [`pow(x, y)`、`exp(x)`], [求 $x^y$、$e^x$。实数版 `pow` 不接受有限负底数配有限非整数指数，负数开立方用 `cbrt`；浮点幂不适合求精确整数幂或模幂], [各一次],
  [`log(x)`、`log2(x)`、`log10(x)`], [自然、以 2、以 10 为底的对数，实数有限结果要求 $x>0$], [各一次],
  [`sin(x)`、`cos(x)`、`tan(x)`], [正弦、余弦、正切；正切在奇数倍的 $pi/2$ 附近对误差很敏感], [各一次],
  [`asin(x)`、`acos(x)`、`atan2(y, x)`], [反正弦、反余弦要求 $-1<=x<=1$；`atan2` 按象限给向量 $(x,y)$ 的角，别交换参数], [各一次],
  [`atan(x)`、`log1p(x)`、`expm1(x)`], [取反正切、$ln(1+x)$（$x> -1$）、$e^x-1$。后两项在 $x$ 很接近 0 时比直接加减 1 更准确], [各一次],
  [`fmod(x, y)`、`isfinite(x)`、`isnan(x)`], [浮点余数与被除数同号（除数非零）；判断是否有限、是否为非数], [各一次],
)
#code-file("/code/stl-library/cmath-api.cpp", title: "整数平方根，保证 r² ≤ n < (r+1)²")
#warn[浮点转整数会向零截断；截断后的值装不下、或输入是非数、无穷时，转换没有定义。即使输入是整数，转浮点也可能丢掉低位：例如比完全平方数小 1 的整数，它的平方根可能被舍入到上面的整数。]

#pagebreak(weak: true)
== cstring 和 cctype：字节与字符 <sec:stl-cstring>

`mem` 开头的函数把长度解释为*字节数*。`str` 开头的函数处理以 `\0` 结尾的 C 字符串，遇到第一个 `\0` 就停。下表中 `dst` 必须有足够空间，`src` 中被读的字节也必须存在。

#api(
  [`memset(dst, x, n)`], [把每个字节设成 `x` 转为 `unsigned char` 的值。`memset(a, 1, sizeof a)` 不会把 `int` 数组填成 1], [$O(n)$],
  [`memcpy(dst, src, n)`、`memmove(dst, src, n)`], [复制字节；只有后者允许两段重叠。不要这样复制 `string`、`vector` 等管理资源的对象], [$O(n)$],
  [`memcmp(a, b, n)`], [按无符号字节作字典序比较，返回值只看正负或零；不代表整数数组的数值顺序], [$O(n)$],
  [`strlen(s)`、`strcmp(s, t)`], [前者数终止符之前的字节，后者按字节比较两串，返回值只看符号], [$O(n)$、$O(min(n,m)+1)$],
  [`strcpy(dst, src)`、`strchr(s, c)`、`strstr(s, t)`], [连同终止符复制整串（不许重叠）；后两者找首个字符、首个子串，返回指针或 `nullptr`], [线性；朴素子串查找 $O((n+1)(m+1))$],
  [`isdigit(c)`、`isalpha(c)`、`isalnum(c)`、`isspace(c)`], [检查数字、字母、字母或数字、空白。真是非零值，不保证为 1], [$O(1)$],
  [`islower(c)`、`isupper(c)`、`tolower(c)`、`toupper(c)`], [判断大小写、转小写、转大写。转换结果是 `int`，没有对应大小写则保留原字符], [$O(1)$],
)
#code-file("/code/stl-library/cstring-api.cpp", title: "逐字节数数字，搬移重叠的字节区间")
#usage[`countDigits("A9-2")` 返回 2。`char s[] = "abcde"; dropPrefix(s, 2);` 后串是 `"cde"`。两个位置共用原数组，复制时要用 `memmove`，并把最后的 `\0` 一起搬过去。]
#warn[字符分类和大小写转换只接受 `EOF` 或 `unsigned char` 能表示的值。若原值是 `char`，先转成 `unsigned char`；若用 `getchar()` 读取，则用 `int` 保留 `EOF`。这些函数不会按 UTF-8 解码汉字。]

#pagebreak(weak: true)
== 字符串与数值转换 <sec:stl-convert>

#api(
  [`stoi(s, &p, base)`、`stoll(s, &p, base)`], [跳过开头空白，读可选符号和数字，返回 `int` 或 `ll`，`size_t p` 记录已读到哪里；整串读完时等于串长。默认十进制，可省略后两项], [$O(n)$],
  [`stod(s, &p)`], [读一个浮点数，允许后缀；与上面两项一样，无有效前缀抛 `invalid_argument`，超范围抛 `out_of_range`], [一次解析，取决于输入长度和实现],
  [`to_string(x)`], [整数转十进制串，符号也计入长度；C++20 的浮点版本不适合控制输出精度], [$O(d)$，$d$ 为位数],
  [`istringstream in(s)`、`in >> x`、`getline(in, t, ',')`], [从字符串按流规则提取；`>>` 默认跳过前导空白，`getline` 读到并丢弃分隔符。读不到时检查流状态], [与读取量有关],
  [`stringstream ss(s)`、`ss.clear()`、`ss.str(t)`], [重复使用同一流时，先清掉失败或文件尾状态，再换入下一串；单换内容不清状态], [清状态为 $O(1)$，新串长 $m$ 时换串 $O(m)$],
  [`ostringstream out`、`out << x`、`out.str()`], [按流格式写入，再取出结果串；`stringstream` 则可读可写], [与写入或复制量有关],
)
#code-file("/code/stl-library/convert-api.cpp", title: "严格读取一个十进制 long long")
#usage[`stoi("12kg")` 返回 12，而 `parseDecimal("12kg")` 返回 `nullopt`。进制可指定 2 到 36；指定 0 则自动识别十六进制前缀和八进制前导零。]

== GCC 内建函数和 C++20 的 bit <sec:stl-bit>

这些调用处理的是*一整个机器字*。下表以比赛常见的 32 位 `unsigned int u` 和 64 位 `unsigned long long v` 为例；所有操作在固定位宽下都是 $O(1)$。高位可能非零时，用错 32 位版本会截掉高位。

#api(
  [`__builtin_popcount(u)`、`__builtin_popcountll(v)`], [数二进制中有几个 1；参数为 0 时返回 0], [$O(1)$],
  [`__builtin_ctz(u)`、`__builtin_ctzll(v)`], [从最低位起有几个连续的 0，即最低 1 位的下标。参数为 0 时没有定义], [$O(1)$],
  [`__builtin_clz(u)`、`__builtin_clzll(v)`], [从最高位起有几个连续的 0，计入位宽中的前导零。参数为 0 时没有定义], [$O(1)$],
  [`__lg(u)`、`__lg(v)`], [libstdc++ 要求参数为正，返回最高 1 位的下标。传 0 不满足前提，无可依赖的结果；64 位也叫 `__lg`], [$O(1)$],
  [`popcount(v)`、`countr_zero(v)`、`countl_zero(v)`], [C++20 标准写法，参数须为无符号整数。$v=0$ 时分别返回 0、位宽、位宽], [$O(1)$],
  [`bit_width(v)`、`has_single_bit(v)`], [写下该数需要几位、是不是 2 的整数次幂；0 分别得到 0 和假], [$O(1)$],
  [`bit_floor(v)`、`bit_ceil(v)`], [向下、向上取 2 的幂；参数 0 分别得到 0、1。向上取的结果必须能用参数类型表示], [$O(1)$],
  [`rotl(v, k)`、`rotr(v, k)`], [按位宽循环左、右移，移出的位从另一头补回；与普通移位不同], [$O(1)$],
)
#code-file("/code/stl-library/bit-api.cpp", title: "只访问掩码中置一的位", note: [每个 1 访问一次])
#usage[`setBits(40)` 得到 `{3, 5}`。要构造第 40 位为 1 的掩码，写 `1ULL << 40`，不要先用 `int` 的 1 移位再转类型。普通整数移位的位数必须小于位宽且非负。]

== random 与 chrono：抽样和计时 <sec:stl-random>

随机引擎建在循环外，对拍时固定种子以便重现输入。测耗时用单调的 `steady_clock`，以免系统校时影响结果。表中令 `using namespace std::chrono; using Ms = milliseconds;`。

#api(
  [`mt19937 g(seed)`、`mt19937_64 h(seed)`、`g()`、`h()`], [初始化引擎后，逐次产生 32 位或 64 位随机数；相同种子和引擎产生相同序列], [生成均摊 $O(1)$],
  [`uniform_int_distribution<int>(a, b)(g)`], [从闭区间 `[a, b]` 等概率取整数，要求 `a <= b`；不写 `g() % n` 来代替], [期望 $O(1)$],
  [`uniform_real_distribution(a, b)(g)`], [从 `[a, b)` 均匀取实数，`a`、`b` 取有限 `double`，`a < b` 且差可表示；不是取闭区间整数], [定长取样],
  [`shuffle(l, r, g)`], [随机打乱可随机访问的区间；每一种位置排列等可能], [$O(n)$],
  [`steady_clock::now()`、`duration_cast<Ms>(dt)`、`ms.count()`], [取两次时间点作差得 `dt`，转为毫秒 `ms` 再取数值；不足整毫秒的部分舍去], [各一次],
)
#block(breakable: false)[
#code-file("/code/stl-library/random-api.cpp", title: "无放回抽取 k 个编号（0 ≤ k ≤ n）")
]
#usage[`mt19937 g(42); auto v = sampleIds(5, 3, g);` 得到三个不同的编号，都在 0 到 4 之间。`auto ms = duration_cast<Ms>(dt);` 的结果用 `ms.count()` 取整毫秒数。]

#pagebreak(weak: true)
== pb_ds：排名树、哈希表和可并堆 <tpl:pbds>

GNU libstdc++ 额外提供这些容器；主模板的万能头不包含它们，要连同下面的头文件一起抄。要一边插删一边问「有多少个键比它小」或「第 $k$ 小是谁」，用下面这棵带子树大小的有序树。

#code-file("/code/stl-library/pbds.cpp", prefix: "pbds", title: "支持排名的有序集合")
#api(
  [`s.insert(x)`、`s.erase(x)`], [插入不同的键、按键删除；重复插入不会增加大小], [$O(log n)$],
  [`s.order_of_key(x)`], [返回严格小于 `x` 的键数，不要求 `x` 本身存在], [$O(log n)$],
  [`s.find_by_order(k)`], [下标从 0 开始，返回第 `k` 项的位置；`k >= s.size()` 时返回 `s.end()`], [$O(log n)$],
  [`cnt[x]`、`cnt.find(x)`、`cnt.erase(x)`], [`gp_hash_table` 按键取值（缺键则插入）、找位置（缺键为 `end()`）、按键删。重分桶需重新安置各键], [均摊期望 $O(1)$；最坏查找 $O(n)$，重建 $O(n^2)$],
  [`a.push(x)`、`a.top()`、`a.pop()`], [配对堆插入、取最大值、删除最大值；后两项要求非空], [$O(1)$、$O(1)$、均摊 $O(log n)$],
  [`a.join(b)`、`a.empty()`], [把另一个同类型配对堆 `b` 并入 `a`，`b` 变空；后者判空。不要把自己并入自己], [$O(1)$],
)
#usage[`ordered_set<pii> s; s.insert({5, 0}); s.insert({5, 1});` 用不同编号保存两份 5。编号非负且唯一时，`s.order_of_key({5, -1})` 正好是严格小于 5 的元素个数。不能改用非严格比较 `less_equal` 来保留重复键。]
#code-file("/code/stl-library/pbds-api.cpp", title: "开放寻址哈希表与可并大根堆")
#usage[`Counts cnt; ++cnt[7];` 得到键 7 的计数 1。`MeldHeap a, b;` 装入元素后，`meldMax(a, b)` 返回合并后的堆顶；都为空时返回 `nullopt`。显式写 `__gnu_pbds::priority_queue`，以免与标准堆同名。整数键若需要随机哈希，可用 @tpl:chash 的 `SafeHash` 作 `gp_hash_table` 的第三个模板参数。]
