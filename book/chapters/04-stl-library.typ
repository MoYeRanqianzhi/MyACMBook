#import "../theme/theme.typ": *
#let api = ftable.with(columns: (2.3fr, 3fr, 1fr), header: ([调用], [结果与前提], [时间]))

= 算法与库函数手册 <sec:stl-library>

== algorithm：排序、查找和排列 <sec:stl-algorithm>

下表中 `l`、`r` 是同一个序列上的迭代器，表示左闭右开区间 `[l, r)`，区间长度为 $n$。`all(v)` 是主模板中的宏，
展开为 `v.begin(), v.end()`。`pred` 是对一个元素返回真或假的函数；`cmp(a, b)` 返回 `true` 表示 `a` 应该排在 `b` 前面。
比较函数必须是严格弱序：两个相等的元素互相比较都要返回 `false`，所以不能用 `<=`；「排在前面」和「相等」都要满足传递性。
比较函数不满足这些要求时，`sort` 可能给出错误结果，甚至越界崩溃。除非另有说明，表中的复杂度假定比较和赋值一个元素都只需 $O(1)$。

=== 排序、部分排序和划分

#api(
  [`sort(l, r)`、`sort(l, r, cmp)`], [默认升序，也可以传入比较函数。相等的元素不一定保持原来的先后顺序。要求随机访问迭代器], [$O(n log n)$],
  [`stable_sort(l, r, cmp)`], [稳定排序：比较函数认为相等的元素，保持输入时的先后顺序。要求随机访问迭代器], [$O(n log n)$；内存不足时 $O(n log^2 n)$],
  [`partial_sort(l, m, r)`], [设 `k = m - l`。把最小的 `k` 个元素按升序放到前 `k` 个位置，其余元素的顺序不确定], [$O(n log k)$],
  [`nth_element(l, m, r)`], [执行后，`*m` 等于整体排序后这个位置上的值；它左边的元素都不大于它，右边的都不小于它，但两边内部没有排序], [平均 $O(n)$],
  [`partition(l, r, pred)`、`is_partitioned(l, r, pred)`], [把满足条件的元素移到前面，返回第一个不满足条件的位置，不保持原顺序；判断区间是否已经这样分好], [$O(n)$],
  [`make_heap(l, r)`、`sort_heap(l, r)`], [把区间整理成大根堆；把一个大根堆排成升序（之后就不再是堆）], [$O(n)$、$O(n log n)$],
  [`push_heap(l, r)`、`pop_heap(l, r)`], [`push_heap`：先把新元素放在末尾，再调用它恢复堆。`pop_heap`：把堆顶换到最后一个位置，`[l, r - 1)` 仍是堆；它不删除元素，堆不能为空], [$O(log n)$],
  [`is_sorted(l, r)`], [判断区间是否非降序。空区间和只有一个元素的区间都算有序], [$O(n)$],
)
#code-file("/code/stl-library/algorithm-api.cpp", title: "只输出最小的 k 个数（0 ≤ k ≤ n）", note: [平均 $O(n + k log k)$])

=== 查找、计数和二分

#api(
  [`find(l, r, x)`、`find_if(l, r, pred)`], [第一个等于 `x`、第一个满足条件的元素的位置；找不到时返回 `r`], [$O(n)$],
  [`count(l, r, x)`、`count_if(l, r, pred)`], [等于 `x`、满足条件的元素个数。不要求有序], [$O(n)$],
  [`all_of(l, r, pred)`、`any_of(l, r, pred)`、`none_of(l, r, pred)`], [是否全部满足、至少一个满足、全都不满足。对空区间，三者依次返回真、假、真], [$O(n)$],
  [`adjacent_find(l, r)`、`search(l, r, a, b)`], [第一对相邻且相等的元素中前一个的位置；第一个与 `[a, b)` 完全相同的片段的起点。找不到时都返回 `r`], [$O(n)$、$O(n m)$],
  [`equal(l, r, a, b)`、`lexicographical_compare(l, r, a, b)`], [两段是否逐个相等；前一段的字典序是否更小。两段的长度可以不同], [$O(min(n, m))$],
  [`min_element(l, r)`、`max_element(l, r)`], [第一个最小值、第一个最大值的位置。空区间返回 `r`，这时不能用 `*` 取值], [$O(n)$],
  [`minmax_element(l, r)`], [同时返回第一个最小值和最后一个最大值的位置；空区间返回 `{r, r}`], [$O(n)$],
  [`lower_bound(l, r, x)`、`upper_bound(l, r, x)`], [区间必须已按升序排好。返回第一个 $>= x$、第一个 $> x$ 的位置；不存在时返回 `r`], [$O(log n)$],
  [`equal_range(l, r, x)`、`binary_search(l, r, x)`], [区间必须已按升序排好。返回所有等于 `x` 的元素构成的区间；只判断 `x` 是否存在], [$O(log n)$],
)
#tip[二分查找必须和排序用同一种顺序。`v` 按降序排列时，要写 `lower_bound(all(v), x, greater<int>())`，找到的是第一个不大于 `x` 的数。
对 `set`、`map` 求下界时要用成员函数 `s.lower_bound(x)`：它们的迭代器只能一步一步移动，用通用的 `lower_bound` 会变成 $O(n)$。]

=== 去重、复制、归并和排列

把结果写到 `out` 指向的数组时，`out` 后面必须已经有足够多的元素。`reserve` 只预留空间，并没有创建元素，不能当作写入的位置；
要往空的 `vector` 里依次追加，把 `out` 写成 `back_inserter(v)`。下表中两个输入区间的长度分别为 $n$、$m$。

#api(
  [`unique(l, r)`、`remove(l, r, x)`、`remove_if(l, r, pred)`], [去掉相邻的重复元素、删除等于 `x` 的元素、删除满足条件的元素。留下的元素保持原来的顺序，被移到前面；函数返回新的末尾，容器长度不变], [$O(n)$],
  [`reverse(l, r)`、`rotate(l, m, r)`], [反转区间；把 `[m, r)` 移到前面，即整体循环左移 `m - l` 位，返回原来的 `*l` 现在所在的位置], [$O(n)$],
  [`next_permutation(l, r)`、`prev_permutation(l, r)`], [变成字典序的下一个、上一个排列，成功时返回 `true`。已经是最后一个（或第一个）排列时，变回第一个（或最后一个）并返回 `false`], [$O(n)$],
  [`fill(l, r, x)`、`fill_n(l, k, x)`], [把区间内的元素、从 `l` 开始的 `k` 个元素都设为 `x`], [$O(n)$、$O(k)$],
  [`copy(l, r, out)`、`copy_backward(l, r, e)`], [`copy` 从前往后复制到 `out` 开始的位置，`out` 不能在 `[l, r)` 内；`copy_backward` 从后往前复制，最后一个元素放在 `e` 的前一个位置], [$O(n)$],
  [`copy_if(l, r, out, pred)`、`replace(l, r, x, y)`], [按原顺序复制满足条件的元素，输入和输出不能重叠；把区间内所有的 `x` 改成 `y`], [$O(n)$],
  [`transform(l, r, out, f)`], [对每个元素 `x`，把 `f(x)` 写到对应的输出位置。`out` 可以等于 `l`，这样就是原地修改], [$O(n)$],
  [`merge(l, r, a, b, out)`], [把两段升序区间合并成一段升序序列，重复的元素都保留。输出不能和输入重叠], [$O(n+m)$],
  [`set_union(l, r, a, b, out)`、`set_intersection(l, r, a, b, out)`、`set_difference(l, r, a, b, out)`], [两段都必须是升序，输出不能和输入重叠。某个值在两段中分别出现 $u$、$v$ 次时，并集、交集、差集中分别有 $max(u, v)$、$min(u, v)$、$max(u - v, 0)$ 个], [$O(n+m)$],
  [`min(x, y)`、`max(x, y)`、`clamp(x, lo, hi)`、`swap(x, y)`], [较小值、较大值、把 `x` 限制在闭区间 `[lo, hi]` 内、交换。`clamp` 要求 `lo <= hi`。前三个返回的是引用，要用普通变量保存结果，不要写 `auto& m = min(x, 1);`], [$O(1)$],
)
#warn[`unique` 只把每个元素和它前面留下的那个元素比较，所以只能去掉*相邻*的重复。对 `{2, 1, 2, 2}` 执行后，前面留下的是 `{2, 1, 2}`，
仍然有两个 2。要去掉所有重复，先排序，再写 `v.erase(unique(all(v)), v.end())`。]

== 组合用法：离散化、区间计数、枚举排列 <sec:stl-idioms>

值很大、只关心大小关系时，可以离散化：把出现过的值排序、去重，再用 `lower_bound` 查出每个原值在其中的下标，作为它的新编号。
要统计有多少个数落在闭区间 `[lo, hi]` 内，就在*保留了重复元素*的有序数组上查两个边界，再相减。两种做法都靠二分，
但统计个数时不能用去重后的数组。

#code-file("/code/stl-library/idioms-api.cpp", title: "三个可以直接调用的组合用法")
#usage[`ranks({8, -2, 8, 5})` 得到 `{2, 0, 2, 1}`，耗时 $O(n log n)$。`rangeCount({1, 2, 2, 5}, 2, 4)` 得到 2，每次查询 $O(log n)$。
`permutations({1, 1, 2}, visit)` 依次把 112、121、211 三种排列交给 `visit`，生成每一种最多需要 $O(n)$。]

== numeric：求和、前缀和与 gcd <sec:stl-numeric>

#api(
  [`accumulate(l, r, 0LL)`], [从左到右求和，空区间返回初值。求和用的类型由初值决定：初值写 `0` 就按 `int` 计算，溢出后再赋给 `ll` 也没用], [$O(n)$],
  [`iota(l, r, x)`], [依次填入 `x`、`x + 1`、`x + 2`……], [$O(n)$],
  [`partial_sum(l, r, out)`、`adjacent_difference(l, r, out)`], [写出前缀和、相邻两项的差；两者输出的第一项都等于输入的第一项。`out` 可以等于 `l`], [$O(n)$],
  [`inner_product(l, r, a, 0LL)`], [与从 `a` 开始的序列求点积。每一项先按元素的类型相乘再累加，所以两个 `int` 的乘积仍可能溢出；需要时先把一个序列存成 `ll`], [$O(n)$],
  [`gcd(a, b)`、`lcm(a, b)`], [最大公约数、最小公倍数，结果非负。`gcd(0, 0)` 为 0；只要有一个数是 0，`lcm` 就是 0], [$O(log max(|a|, |b|))$],
  [`midpoint(a, b)`], [两个整数的中点，不会因为先求和而溢出。和为奇数时，结果偏向 `a`], [$O(1)$],
)
`gcd` 和 `lcm` 要求两个数的绝对值都能表示出来，`lcm` 的结果也要装得下，所以 `gcd(LLONG_MIN, 0LL)` 这样的调用不行。
`partial_sum` 累加时用的是*输入*元素的类型，而不是输出的类型。

#code-file("/code/stl-library/numeric-api.cpp", title: "首项为 0 的 long long 前缀和")
#usage[`prefixSums({4, -2, 7})` 得到 `{0, 4, 2, 9}`；下标在 `[1, 3)` 内的元素之和是 `9 - 4 = 5`。]

== cmath：取整、距离和角度 <sec:stl-cmath>

下表的函数都按浮点数计算，结果是近似值，复杂度都可以看成 $O(1)$。三角函数的角度单位都是弧度，圆周率可以用 `numbers::pi_v<long double>`（C++20）。

#api(
  [`abs(x)`、`fabs(x)`], [绝对值。`abs` 按参数类型返回整数或浮点数，`fabs` 总是返回浮点数。`abs(INT_MIN)` 装不下，结果没有定义], [$O(1)$],
  [`floor(x)`、`ceil(x)`、`trunc(x)`], [向下取整、向上取整、向零取整，返回的仍是浮点数。`floor(-1.2)` 是 −2，`trunc(-1.2)` 是 −1], [$O(1)$],
  [`round(x)`、`llround(x)`], [四舍五入，正好在中间时远离零取整。`round` 返回浮点数，`llround` 返回 `long long`（结果要装得下）], [$O(1)$],
  [`sqrt(x)`、`cbrt(x)`、`hypot(x, y)`], [平方根（要求 $x >= 0$）、立方根（$x$ 可以为负）、$sqrt(x^2 + y^2)$。`hypot` 不会在计算平方和时溢出], [$O(1)$],
  [`pow(x, y)`、`exp(x)`], [$x^y$、$e^x$。底数为负、指数不是整数时 `pow` 没有实数结果，负数开立方要用 `cbrt`。整数的幂和模幂要自己写快速幂，不要用浮点的 `pow`], [$O(1)$],
  [`log(x)`、`log2(x)`、`log10(x)`], [以 $e$、2、10 为底的对数，要求 $x > 0$], [$O(1)$],
  [`sin(x)`、`cos(x)`、`tan(x)`], [正弦、余弦、正切。$x$ 接近 $pi \/ 2$ 的奇数倍时，`tan` 的误差会很大], [$O(1)$],
  [`asin(x)`、`acos(x)`、`atan2(y, x)`], [反正弦、反余弦要求 $-1 <= x <= 1$。`atan2(y, x)` 返回向量 $(x, y)$ 的角度，范围 $(-pi, pi]$；注意 `y` 在前], [$O(1)$],
  [`atan(x)`、`log1p(x)`、`expm1(x)`], [反正切、$ln(1 + x)$（要求 $x > -1$）、$e^x - 1$。$x$ 很接近 0 时，后两个比直接写 `log(1 + x)`、`exp(x) - 1` 准确得多], [$O(1)$],
  [`fmod(x, y)`、`isfinite(x)`、`isnan(x)`], [浮点数取余，结果与 `x` 同号（`y` 不能为 0）；是否是有限数；是否是 NaN], [$O(1)$],
)
#code-file("/code/stl-library/cmath-api.cpp", title: "整数平方根，保证 r² ≤ n < (r+1)²")
#warn[浮点数转成整数时向零截断。截断后的值装不下，或者原来是 NaN、无穷大时，结果没有定义。整数转成浮点数也可能丢掉低位：
例如一个比完全平方数小 1 的大整数，`sqrt` 可能被舍入成那个完全平方数的平方根，所以开方后要像上面的代码一样用整数修正。]

#pagebreak(weak: true)
== cstring 和 cctype：字节与字符 <sec:stl-cstring>

以 `mem` 开头的函数，长度参数都是*字节数*。以 `str` 开头的函数处理以 `\0` 结尾的 C 风格字符串，遇到第一个 `\0` 就停止。
下表中 `dst` 必须有足够的空间，`src` 中要读的字节也必须都存在。

#api(
  [`memset(dst, x, n)`], [把 `n` 个字节都设成 `x`（只取 `x` 的低 8 位）。所以 `memset(a, 1, sizeof a)` 不能把 `int` 数组的元素设成 1], [$O(n)$],
  [`memcpy(dst, src, n)`、`memmove(dst, src, n)`], [复制 `n` 个字节；两段内存可能重叠时只能用 `memmove`。不要用它们复制 `string`、`vector` 这类对象], [$O(n)$],
  [`memcmp(a, b, n)`], [把字节当作无符号数，按字典序比较，只看结果的正负或零。它不等于整数数组按数值比较的结果], [$O(n)$],
  [`strlen(s)`、`strcmp(s, t)`], [`\0` 之前的字节数；按字节比较两个串，只看结果的正负或零], [$O(n)$、$O(min(n, m))$],
  [`strcpy(dst, src)`、`strchr(s, c)`、`strstr(s, t)`], [连同 `\0` 一起复制整个串（两段不能重叠）；找字符 `c` 第一次出现的位置、找子串 `t` 第一次出现的位置，返回指针，找不到时返回 `nullptr`], [`strstr` 最坏 $O(n m)$，其余 $O(n)$],
  [`isdigit(c)`、`isalpha(c)`、`isalnum(c)`、`isspace(c)`], [是否是数字、字母、字母或数字、空白字符。为真时返回非零值，不一定是 1], [$O(1)$],
  [`islower(c)`、`isupper(c)`、`tolower(c)`、`toupper(c)`], [是否是小写、大写字母；转成小写、大写。转换结果是 `int`，不是字母时原样返回], [$O(1)$],
)
#code-file("/code/stl-library/cstring-api.cpp", title: "统计数字字符，移动有重叠的字节区间")
#usage[`countDigits("A9-2")` 返回 2。执行 `char s[] = "abcde"; dropPrefix(s, 2);` 后，`s` 变成 `"cde"`。源和目标在同一个数组里，
有重叠，所以要用 `memmove`，并且把末尾的 `\0` 一起移过去。]
#warn[字符分类和大小写转换函数的参数只能是 `EOF` 或 `unsigned char` 范围内的值。参数是 `char` 时，先转成 `unsigned char`；
用 `getchar()` 读入时，用 `int` 保存结果，才能区分 `EOF`。这些函数不认识 UTF-8 编码的汉字。]

#pagebreak(weak: true)
== 字符串与数值转换 <sec:stl-convert>

#api(
  [`stoi(s, &p, base)`、`stoll(s, &p, base)`], [跳过开头的空白，读入可选的正负号和数字，返回 `int` 或 `long long`。`size_t p` 记录读到了哪里，整个串都读完时 `p` 等于串长。`base` 默认是 10；后两个参数可以省略], [$O(n)$],
  [`stod(s, &p)`], [读入一个浮点数，后面可以有其他字符。三个函数在开头没有数字时都抛出 `invalid_argument`，超出范围时抛出 `out_of_range`], [$O(n)$],
  [`to_string(x)`], [把整数转成十进制字符串，负数带负号。浮点数不要用它输出，它没法控制小数位数], [$O(d)$，$d$ 为位数],
  [`istringstream in(s)`、`in >> x`、`getline(in, t, ',')`], [像读输入一样从字符串中读取。`>>` 会跳过前面的空白；`getline` 读到分隔符为止，分隔符读掉但不存入 `t`。读完后要检查是否读取成功], [与读入的长度成正比],
  [`stringstream ss(s)`、`ss.clear()`、`ss.str(t)`], [重复使用同一个流时，先用 `clear()` 清除读完或失败的状态，再用 `str(t)` 换成新的字符串。只换字符串而不清除状态，后面的读取都会失败], [与新串的长度成正比],
  [`ostringstream out`、`out << x`、`out.str()`], [像输出一样写进字符串，最后用 `str()` 取出结果。`stringstream` 既能读也能写], [与写入的长度成正比],
)
#code-file("/code/stl-library/convert-api.cpp", title: "严格地读入一个十进制 long long")
#usage[`stoi("12kg")` 返回 12，而 `parseDecimal("12kg")` 返回 `nullopt`。`base` 可以是 2 到 36；写 0 时自动识别：
以 `0x` 开头按十六进制，以 `0` 开头按八进制。]

== GCC 内建函数和 C++20 的 bit <sec:stl-bit>

这些函数处理的是一个完整的整数的二进制位。下表以 32 位的 `unsigned int u` 和 64 位的 `unsigned long long v` 为例，
所有操作都是 $O(1)$。参数的高 32 位可能不为 0 时，必须用带 `ll` 的版本，否则高位会被截掉。

#api(
  [`__builtin_popcount(u)`、`__builtin_popcountll(v)`], [二进制中 1 的个数；参数为 0 时返回 0], [$O(1)$],
  [`__builtin_ctz(u)`、`__builtin_ctzll(v)`], [末尾有几个连续的 0，也就是最低的 1 所在的位的下标。参数为 0 时没有定义], [$O(1)$],
  [`__builtin_clz(u)`、`__builtin_clzll(v)`], [开头有几个连续的 0（按 32 位或 64 位计算）。参数为 0 时没有定义], [$O(1)$],
  [`__lg(u)`、`__lg(v)`], [最高的 1 所在的位的下标，即 $floor(log_2 x)$；32 位和 64 位都写 `__lg`。参数必须为正，传 0 的结果不可靠], [$O(1)$],
  [`popcount(v)`、`countr_zero(v)`、`countl_zero(v)`], [C++20 的标准写法，参数必须是无符号整数。参数为 0 时，依次返回 0、位数、位数], [$O(1)$],
  [`bit_width(v)`、`has_single_bit(v)`], [写出这个数需要几位、它是不是 2 的幂。参数为 0 时分别得到 0 和 `false`], [$O(1)$],
  [`bit_floor(v)`、`bit_ceil(v)`], [不超过 `v` 的最大的 2 的幂、不小于 `v` 的最小的 2 的幂；参数为 0 时分别得到 0、1。`bit_ceil` 的结果必须能用参数的类型表示], [$O(1)$],
  [`rotl(v, k)`、`rotr(v, k)`], [循环左移、循环右移 `k` 位：从一端移出的位从另一端补回来，这和普通的移位不同], [$O(1)$],
)
#code-file("/code/stl-library/bit-api.cpp", title: "只访问掩码中为 1 的位", note: [每个 1 访问一次])
#usage[`setBits(40)` 得到 `{3, 5}`。要得到第 40 位为 1 的掩码，写 `1ULL << 40`；写成 `1 << 40` 时，`1` 是 `int`，移位结果没有定义。
普通移位的位数必须非负，并且小于这个类型的位数。]

== random 与 chrono：随机数和计时 <sec:stl-random>

随机数引擎要在循环外面创建一次，不要每次用时都新建。对拍时固定种子，出错的数据才能重现。测量耗时要用 `steady_clock`，
它不会因为系统调整时间而倒退。表中假定已经写了 `using namespace std::chrono; using Ms = milliseconds;`。

#api(
  [`mt19937 g(seed)`、`mt19937_64 h(seed)`、`g()`、`h()`], [用种子创建引擎；每次调用产生一个 32 位或 64 位的随机数。种子相同时，产生的序列也相同], [每次均摊 $O(1)$],
  [`uniform_int_distribution<int>(a, b)(g)`], [在闭区间 `[a, b]` 内等概率地取一个整数，要求 `a <= b`。不要用 `g() % n` 代替，那样不是等概率], [期望 $O(1)$],
  [`uniform_real_distribution(a, b)(g)`], [在 `[a, b)` 内均匀地取一个实数，要求 `a < b`], [$O(1)$],
  [`shuffle(l, r, g)`], [随机打乱区间，每一种排列出现的概率相同。要求随机访问迭代器], [$O(n)$],
  [`steady_clock::now()`、`duration_cast<Ms>(dt)`、`ms.count()`], [取当前时刻；两个时刻相减得到时长 `dt`，转成毫秒 `ms`；取出毫秒数（不足 1 毫秒的部分舍去）], [$O(1)$],
)
#block(breakable: false)[
#code-file("/code/stl-library/random-api.cpp", title: "不放回地抽取 k 个编号（0 ≤ k ≤ n）")
]
#usage[执行 `mt19937 g(42); auto v = sampleIds(5, 3, g);` 后，`v` 中是三个不同的编号，都在 0 到 4 之间。计时的写法如下：
```cpp
auto t0 = steady_clock::now();
// 运行要测的代码
auto ms = duration_cast<Ms>(steady_clock::now() - t0);
cerr << ms.count() << " ms\n";
```
]

#pagebreak(weak: true)
== pb_ds：排名树、哈希表和可并堆 <tpl:pbds>

GCC 的标准库还额外提供了一些容器，统称 pb_ds。主模板的 `<bits/stdc++.h>` 不包含它们，要把下面的 `#include` 一起抄上。
如果需要一边插入、删除，一边查询「有多少个数比 `x` 小」或「第 $k$ 小的数是多少」，就用下面这棵能求排名的平衡树。

#code-file("/code/stl-library/pbds.cpp", prefix: "pbds", title: "支持排名的有序集合")
#api(
  [`s.insert(x)`、`s.erase(x)`], [插入、按值删除。它和 `set` 一样不保存重复的值，重复插入不会增加元素个数], [$O(log n)$],
  [`s.order_of_key(x)`], [严格小于 `x` 的元素个数。`x` 本身不必在集合中], [$O(log n)$],
  [`s.find_by_order(k)`], [第 `k` 小的元素的位置，`k` 从 0 开始；`k >= s.size()` 时返回 `s.end()`], [$O(log n)$],
  [`cnt[x]`、`cnt.find(x)`、`cnt.erase(x)`], [`gp_hash_table` 的用法和 `unordered_map` 一样：按键取值（键不存在时插入）、查找（找不到时返回 `end()`）、按键删除], [平均 $O(1)$，最坏 $O(n)$],
  [`a.push(x)`、`a.top()`、`a.pop()`], [配对堆：插入、读最大值、删除最大值；后两个要求堆不为空], [$O(1)$、$O(1)$、均摊 $O(log n)$],
  [`a.join(b)`、`a.empty()`], [把同类型的配对堆 `b` 合并进 `a`，之后 `b` 为空；判断是否为空。不能把一个堆合并进它自己], [$O(1)$],
)
#usage[`ordered_set<pii> s; s.insert({5, 0}); s.insert({5, 1});` 用不同的编号保存了两个 5。编号都非负且互不相同时，
`s.order_of_key({5, -1})` 恰好是小于 5 的元素个数。不要把比较函数换成 `less_equal` 来保存重复的值，那样查找和删除都会出错。]
#code-file("/code/stl-library/pbds-api.cpp", title: "哈希表 gp_hash_table 与可合并的大根堆")
#usage[执行 `Counts cnt; ++cnt[7];` 后，键 7 的计数是 1。`MeldHeap a, b;` 放入元素后，`meldMax(a, b)` 返回合并后的最大值，两个堆都为空时返回 `nullopt`。
配对堆的类型要写全 `__gnu_pbds::priority_queue`，否则会和标准库的 `priority_queue` 混淆。整数键需要防构造数据时，
把 @tpl:chash 的 `SafeHash` 作为 `gp_hash_table` 的第三个模板参数。]
