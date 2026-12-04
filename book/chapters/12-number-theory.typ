#import "../theme/theme.typ": *

= 数论

本章中的模数都是正数，余数都取在 $[0, m)$ 内。做题时先想清楚题目要的是整除关系、同余关系，还是精确的整数值：
取模之后仍然可以做加法和乘法，但除法要靠逆元，而逆元不一定存在。用 `int` 作下标的表，上界要小于 `INT_MAX`，还要估算内存是否够用。

== 快速幂与阶乘表 <tpl:qpow>

指数很大时，把指数写成二进制：底数每轮自乘一次，依次得到 $a, a^2, a^4, dots$；指数当前的二进制位是 1 时，就把当前的底数乘进答案。
#code-file("/code/number-theory/qpow.cpp", prefix: "qpow", title: "快速幂、阶乘与逆阶乘", note: [快速幂 $O(log b)$])
#usage[`qpow(3, 4, 10)` 返回 1（$3^4 = 81$）。指数要非负；模数至少为 2，不必是质数；底数为负时，先化成非负的余数。
两个余数的乘积必须装得进 `long long`，所以模数不能超过约 $3 times 10^9$。

后半部分的阶乘表只用于质数模数 `MOD`。先调用 `initComb(N)`，要求 $0 <= N < "MOD"$，建表需要 $O(N + log "MOD")$ 的时间和 $O(N)$ 的空间。
之后调用 `C(n, k)` 时，`n` 必须在 0 到 `N` 之间；`k` 不在 0 到 `n` 之间时返回 0。例如 `initComb(8); C(8, 2);` 得到 28。]

== 让整数自己取模 <tpl:mint>

一个式子里有很多次带取模的加减乘除时，把各项都存成 `Mint`，就不用每算一步都手写一次 `%`，也不会漏掉。
#code-file("/code/number-theory/mint.cpp", prefix: "mint", title: "模整数", note: [加减乘 $O(1)$，除法 $O(log M)$])
#usage[`Mint x = -1; x += 3;` 之后 `x.v` 是 2；`x.pow(0)` 得到 1，`x / 2` 得到 1。`pow` 的指数不能为负。
`Mint` 可以像普通整数一样用 `cin`、`cout` 读写。]
#warn[只做加减乘时，模数可以是合数。加法在 `int` 中进行，所以要求 $2(M - 1)$ 不超过 `INT_MAX`；乘法先转成 `long long` 再取模。
`inv()` 和除法要求 $M$ 是质数、除数不为 0，它们不会检查逆元是否存在。]

== 最大公因数、线性同余与逆元 <tpl:exgcd>

`gcd(a, b)` 只能求出最大公因数。如果还要求一组整数 $x, y$ 使 $a x + b y = gcd(a, b)$，或者要在合数模数下做除法，就用扩展欧几里得算法。
#idea[先对 $b$ 和 $a mod b$ 递归求解，再把 $a mod b$ 写回 $a - floor(a \/ b) b$，就能从下一层的系数推出这一层的系数。
解同余方程 $a x equiv c (mod m)$ 时，令 $g = gcd(a, m)$：只有 $g$ 整除 $c$ 时才有解；有解时把 $a$、$c$、$m$ 同时除以 $g$，
这时 $a$ 与模数互质，就可以求逆元了。]
#code-file("/code/number-theory/exgcd.cpp", prefix: "exgcd", title: "裴蜀系数、逆元与同余合并", note: [求一次逆元 $O(log m)$])
#usage[`ll x, y; ll d = exgcd(30, 18, x, y);` 返回 6，并且 `30*x + 18*y == 6`。直接调用 `exgcd` 时，参数应是非负的 `ll`。
`invMod(-3, 7)` 返回 2；模数可以是任意正的 `ll`，逆元不存在时返回 `-1`，模数为 1 时返回 0。`crt` 的用法见 @sec:math-crt。]

=== 两个未知数都有限制的整数解 <tpl:box-solutions>

求 $a x+b y=c$ 在两个闭区间里的整数解数。设 $a,b>0$，$g=gcd(a,b)$。若 $g$ 不整除 $c$ 就无解；否则把 @tpl:exgcd 给的裴蜀系数乘以 $c \/ g$ 得到一组特解 $(x_0,y_0)$。因为 $a \/ g$ 与 $b \/ g$ 互质，所有解恰好是 $x=x_0+(b \/ g)t, y=y_0-(a \/ g)t$，其中 $t$ 是整数。把两个坐标各自允许的 $t$ 区间取交集，就不会漏数或重数。
#code-file("/code/number-theory/box-solutions.cpp", title: "把闭区间的限制换成对同一个整数的限制", note: [时间 $O(log min(a,b))$])
#usage[`boxSolutions(2,3,12,0,6,0,4)` 返回 3，三个解是 $(0,4),(3,2),(6,0)$。缩放特解之前就要转为 `__int128`；这里把 @sec:cpp-operators 的有符号向上、向下取整也改用这个类型。]
#warn[若有一个系数为零，用另一个系数直接检查整除和范围，留下的自由坐标可取遍自己的区间。若两者都是零，$c=0$ 时整个矩形都是解，否则无解。这些情况不要传给模板。]

=== 线性求一段逆元

在同一个质数 $p$ 下需要 $1$ 到 $n$ 全部的逆元时，不必做 $n$ 次快速幂。把 $p = floor(p \/ i) i + (p mod i)$ 两边模 $p$ 后移项，
就能用比 $i$ 小的数 $p mod i$ 的逆元算出 $i$ 的逆元。
#code-file("/code/number-theory/inverse-table.cpp", title: "连续整数的逆元", note: [时间、空间均为 $O(n)$])
#usage[`auto v = inverseTable(6, 7);` 中 `v[3]` 是 5（$3 times 5 = 15 equiv 1$）。要求 $0 <= n < p$，`p` 是 `int` 范围内的质数。
`v[0]` 只是占位，0 没有逆元。]

=== 例题：绕圈找座位

来源：2020 年 AtCoder Beginner Contest，E 题《Throne》。$n$ 个座位围成一圈，编号为 0 到 $n - 1$，王座在 0 号座位。
你现在坐在 $s$ 号座位上，每次顺时针移动 $k$ 个座位。求最少移动多少次才能第一次到达王座；永远到不了时输出 `-1`。
共 $T <= 100$ 组数据，$2 <= n <= 10^9$，$1 <= s < n$，$1 <= k <= 10^9$。
#idea[移动 $x$ 次后的位置是 $(s + k x) mod n$，要求它等于 0，即 $k x equiv -s (mod n)$。令 $g = gcd(k, n)$：$g$ 不整除 $s$ 时无解；
否则把 $k$、$s$、$n$ 都除以 $g$，再用逆元解出 $x$。所有的解相差 $n \/ g$ 的整数倍，所以解出的最小非负余数就是第一次到达时的移动次数。]
#code-file("/code/number-theory/ex-throne.cpp", title: "把绕圈的步数写成同余方程", note: [每组 $O(log n)$])
#tip[遇到「第一次到达」「第一次重合」这类问题，先写出位置相等的同余方程，不要从起点一步步模拟。]

== 筛质数、欧拉函数与莫比乌斯函数 <tpl:sieve>

很多询问共用同一个上界时，可以先用线性筛求出每个数的最小质因子，顺便求出欧拉函数 $phi(i)$，即 1 到 $i$ 中与 $i$ 互质的数的个数。
线性筛让每个合数只被它的最小质因子筛到一次，所以总时间是 $O(n)$。
#code-file("/code/number-theory/sieve.cpp", prefix: "sieve", title: "最小质因子与欧拉函数", note: [时间、空间均为 $O(n)$])
#usage[调用 `sieve(12);` 会重新建表，覆盖之前的结果。`primes` 按升序存放质数；`minp[12]` 是 2；`phi[12]` 是 4，
表示 1 到 12 中与 12 互质的数有 4 个。下标 0 只是占位；`phi[1]` 是 1。]

只需要判断是不是质数时，埃氏筛就够了。做莫比乌斯反演要用到莫比乌斯函数 $mu$，可以从 `minp` 推出来：$mu(1) = 1$；
$n$ 能被某个质数的平方整除时，$mu(n) = 0$；否则 $n$ 有几个质因子，就乘几次 $-1$。
#code-file("/code/number-theory/prime-tables.cpp", title: "埃氏筛与莫比乌斯函数", note: [埃氏筛 $O(n log log n)$，求 $mu$ 为 $O(n)$])
#usage[`auto p = eratosthenes(12);` 得到下标 0 到 12 的判质表。执行 `sieve(12); auto u = mobius(minp);` 后，`u[6] == 1`、`u[12] == 0`。两张表都不取模。]

=== 例题：两两互质还是整体互质

来源：2020 年 AtCoder Beginner Contest，E 题《Coprime》。给出 $n$ 个正整数，$2 <= n <= 10^6$，每个数都在 1 到 $10^6$ 之间。
如果任意两个数都互质，输出 `pairwise coprime`；否则，如果所有数的最大公因数是 1，输出 `setwise coprime`；两者都不是，输出 `not coprime`。
#idea[不用枚举所有的数对。两个数不互质，就是它们有一个公共的质因子；所以只要记下每个质因子已经出现在几个数中，
某个质因子第二次出现，就说明不是两两互质。先筛出最小质因子，再逐个分解，同一个数里重复的质因子只记一次。
另外维护所有数的最大公因数，用来区分后两种情况。]
#code-file("/code/number-theory/ex-coprime.cpp", title: "按质因子检查冲突", note: [$A = max a_i$，时间 $O(A log log A + n log A)$])
#tip[「任意两个数是否冲突」可以改成「是否有某个质因子被两个数共用」，用 $O(A + n)$ 的空间省掉了数对枚举。]

== 质因数分解、约数个数与约数和 <sec:trial-factor>

只分解少数几个数时，从 2 开始试除到 $sqrt(n)$ 就够了。设 $n$ 的分解中质数 $p$ 的指数是 $e$，那么 $n$ 的约数可以含 0 到 $e$ 个 $p$，
不同质数的选择互不影响。所以约数个数是所有 $e + 1$ 的乘积，约数和是所有 $1 + p + dots + p^e$ 的乘积。
#code-file("/code/number-theory/trial-factor.cpp", title: "试除与约数统计", note: [时间 $O(sqrt(n))$])
#usage[`trialFactor(12)` 依次返回 `(2, 2)`、`(3, 1)`，即 $12 = 2^2 times 3$；`divisorStats(12)` 返回 `{6, 28}`，即 12 有 6 个约数，约数和是 28。
输入 1 时分解结果为空，约数个数和约数和都是 1。结果不取模，约数和要能用 `ll` 表示。]

=== 压缩同一位置结尾的子数组的最大公约数 <tpl:ending-gcd>

在右端加上正整数 $x$ 后，新出现的区间要么只有 $x$，要么是上一步的某个区间接上 $x$。把旧区间从短到长排列时，每个最大公约数都整除前一个。接上 $x$ 后整除关系仍然成立，所以相同的值必定相邻，只需要把它们的区间数相加。值每次严格下降时至少减半，若元素最大为 $M$，每个右端点只有 $O(1+log M)$ 组。
#block(breakable: false)[
#code-file("/code/number-theory/ending-gcd.cpp", title: "把旧的公约数组延长一位", note: [每步做 $O(1+log M)$ 次 gcd])
]
#usage[从空表开始，依次把 `endingGcd` 的返回值传给下一步。例如读完 `{6,10}` 时表为 `{{10,1},{2,1}}`。再读一个 10，`endingGcd({{10,1},{2,1}}, 10)` 返回 `{{10,2},{2,1}}`。]
#warn[每组的第二项是区间数，不是不同公约数的个数；这里用 `int` 保存，要求数组长度不超过 `INT_MAX`。这里只从左向右扫描，不能在改动数组中间的一项后只更新那一个右端点。]

== 中国剩余定理与扩展 CRT <sec:math-crt>

给出若干组「余数、模数」，求同时满足所有同余方程的整数。模数两两互质时，中国剩余定理保证一定有解，而且解每隔各模数之积重复一次。
模数不互质时，可以用 @tpl:exgcd 中的 `crt` 把方程逐个合并。
#idea[设已经合并好的方程的解是 $R + M k$（$k$ 为任意整数）。加入新方程 $x equiv r (mod m)$ 时，要解 $M k equiv r - R (mod m)$。
令 $g = gcd(M, m)$：$g$ 不整除 $r - R$ 时无解；否则解出 $k$，合并后的模数是 $M (m \/ g)$，也就是 $M$ 和 $m$ 的最小公倍数。
每合并一个方程，只需调用一次扩展欧几里得。]
#usage[`crt({2, 4}, {6, 8})` 返回 `{20, 24}`，表示所有的解是 $20 + 24 k$。两个数组的长度相同；余数可以是负数，模数必须是正数，
所有模数的最小公倍数不能超过 `LLONG_MAX`。无解时返回 `{-1, -1}`；方程组为空时返回 `{0, 1}`。]

== 大整数判质与随机分解 <tpl:pollard>

要分解接近 $2^64$ 的数时，试除到平方根太慢。先用 Miller-Rabin 判断它是不是质数，只对合数运行 Pollard-Rho 找因子。
#idea[Miller-Rabin：把 $n - 1$ 写成 $d times 2^s$，其中 $d$ 是奇数。对每个底数 $a$，先算 $x=a^d mod n$。若 $x=0$，跳过这个底数；否则从 $x$ 开始连续平方，每次对 $n$ 取模，最多再检查 $s-1$ 项。若 $n$ 是质数，这串余数要么从 1 开始，要么有一项等于 $n-1$。不满足时，$n$ 一定是合数。代码中的七个固定底数，对所有 64 位无符号整数都能判断正确。

Pollard-Rho：让两个速度不同的指针在一个伪随机序列上走。按 $n$ 的某个质因子 $p$ 取模时，它们可能比按 $n$ 取模更早相遇；
这时两个值之差与 $n$ 的最大公因数，就可能是 $n$ 的一个非平凡因子。按随机序列估计，找到质因子 $p$ 大约需要 $sqrt(p)$ 步，但这不是最坏情况的保证。]
#code-file("/code/number-theory/pollard.cpp", prefix: "pollard", title: "Miller-Rabin 与 Pollard-Rho", note: [判质 $O(log n)$ 次模乘；分解的用时取决于最小的质因子])
#usage[`isPrime(1)` 为假；`factorize(84)` 返回排好序的 `{2, 2, 3, 7}`。输入是正的 `u64`，输入 1 时返回空数组。
只有已经知道 $n$ 是合数时，才能直接调用 `pollard`。`mulMod` 用 128 位整数计算乘积，乘积超过 `ll` 也没有关系。]
#warn[模板把一批差值累乘后再求最大公因数。结果等于 $n$ 并不说明 $n$ 是质数：可能这一批里同时碰到了不同的因子，也可能两个指针完全重合了。
遇到这种情况，模板会退回去逐个检查，必要时换一个随机序列重来。]

== 离散对数：BSGS 与扩展 BSGS <sec:math-bsgs>

题目给出 $a$、$b$、$m$，要求使 $a^x equiv b (mod m)$ 成立的最小非负整数 $x$。当 $a$ 与 $m$ 互质时，取步长 $s = ceil(sqrt(m))$，
把 $x$ 写成 $i s + j$（$0 <= j < s$）。先把所有的「小步」$a^j$ 存进哈希表，再让目标 $b$ 每次乘上 $a^(-s)$（一个「大步」），到表里查找。
#idea[$a$ 与 $m$ 不互质时，把方程写成 $k a^x equiv b (mod m)$，开始时 $k = 1$。每一轮先检查当前的 $k$ 是否已经等于 $b$，
等于的话，已经拿出的 $a$ 的个数就是答案。否则从 $a^x$ 中拿出一个 $a$：令 $g = gcd(a, m)$，$g$ 不整除 $b$ 时无解；
能整除时，把 $b$ 和 $m$ 都除以 $g$，把 $k$ 乘以 $a \/ g$。重复这一步，直到 $a$ 与新的模数互质，再把目标设为 $b k^(-1)$，
用上面的方法求出剩下的指数。最终的答案要加上拿出的 $a$ 的个数。]
#code-file("/code/number-theory/discrete-log.cpp", title: "最小非负离散对数", note: [期望时间、空间 $O(sqrt(m))$])
#usage[要先抄 @tpl:exgcd。`discreteLog(2, 4, 8)` 返回 2，`discreteLog(2, 3, 8)` 返回 `-1`。模数可以是任意正的 `int`，两个余数相乘用 `ll`。
指数从 0 开始，约定 $a^0 = 1$。]

== 原根与乘法阶 <sec:math-order>

当 $a$ 与 $m$ 互质时，使 $a^k equiv 1 (mod m)$ 成立的最小正整数 $k$ 叫作 $a$ 模 $m$ 的乘法阶。它一定整除 $phi(m)$。所以从 $phi(m)$ 出发，
依次试着去掉一个质因子：去掉后 $a$ 的这个次幂仍然等于 1，就真的去掉，否则保留。
#code-file("/code/number-theory/order.cpp", title: "乘法阶与最小原根", note: [试除分解 $phi(m)$；每检查一次用 $O(log m)$ 次模乘])
#usage[要先抄 @sec:trial-factor 和 @tpl:qpow。`order(2, 7)` 返回 3（$2^3 = 8 equiv 1$）。要求 $m >= 2$ 在 `int` 范围内，$0 <= a < m$，并且 $a$ 与 $m$ 互质。

`primitiveRoot(7)` 返回 3：它从小到大枚举，返回第一个阶等于 $phi(m)$ 的数；模数没有原根时（例如 8）返回 `-1`。
没有原根时它会一直试到 $m - 1$，最坏需要 $O(m log^2 m)$，所以不要对很大的合数模数盲目调用。]

== 整除分块 <sec:math-blocks>

要求 $sum_(i=1)^n floor(n \/ i)$ 这类和时，不要逐项计算。设区间左端点 $l$ 处的商是 $q = floor(n \/ l)$，那么商仍等于 $q$ 的最大下标是 $floor(n \/ q)$，
这一整段可以一起算。$i <= sqrt(n)$ 的下标只有约 $sqrt(n)$ 个；$i > sqrt(n)$ 时商小于 $sqrt(n)$，也只有约 $sqrt(n)$ 种。所以总共只有 $O(sqrt(n))$ 段。
#code-file("/code/number-theory/divisor-blocks.cpp", title: "商相同的闭区间与互质数对", note: [一个商 $O(sqrt(n))$，两个商 $O(sqrt(n) + sqrt(m))$])
#usage[`floorSum(4)` 计算 `4/1 + 4/2 + 4/3 + 4/4`，结果是 8。`n`、`m` 是非负的 `int`，范围为空时返回 0。
同时要求 $floor(n \/ l)$ 和 $floor(m \/ l)$ 都不变时，分别求出两者的右端点，取较小的那个。`coprimePairs` 用到的 $mu$ 的前缀和见 @sec:math-mobius。]

== 莫比乌斯反演 <sec:math-mobius>

有些题目容易统计「是 $d$ 的倍数」的情况，问的却是「恰好等于 $d$」，这时可以用莫比乌斯反演把多算的部分减掉。它依据的事实是：
$n$ 的所有约数 $d$ 的 $mu(d)$ 之和，在 $n = 1$ 时是 1，在 $n > 1$ 时是 0。下表中的下标都在 1 到 $N$ 之间；第二行对 $n$ 在这个范围内的所有倍数 $j$ 求和。
#ftable(columns: (1fr, 1fr), header: ([已知的和], [恢复原函数]),
  [$F(n)=sum_(d divides n) f(d)$], [$f(n)=sum_(d divides n) mu(d) F(n \/ d)$],
  [$G(n)=sum_(n divides j) f(j)$], [$f(n)=sum_(n divides j) mu(j \/ n) G(j)$],
)
#usage[统计 $1 <= x <= n$、$1 <= y <= m$ 中互质的有序数对 $(x, y)$ 时，每个 $d$ 贡献 $mu(d) floor(n \/ d) floor(m \/ d)$，再用整除分块求和。
例如执行 `sieve(4); auto u = mobius(minp); vector<ll> s(5); partial_sum(all(u), s.begin());` 之后，`coprimePairs(3, 4, s)` 返回 9。
前缀和数组的 `s[0]` 必须是 0。]

=== 按最大公约数统计下标对 <tpl:pair-gcd>

给定 $n$ 个不超过 $M$ 的正整数（$n$ 在 `int` 范围内），先统计每个值出现几次。把值为 $d$ 的倍数的频数加起来，记作 $c$：从这 $c$ 个数里任选两个，gcd 都是 $d$ 的倍数。从大到小枚举 $d$，从 $binom(c,2)$ 中扣掉 gcd 恰好是 $2d,3d,dots$ 的数对，剩下的 gcd 就恰好等于 $d$。
#block(breakable: false)[
#code-file("/code/number-theory/pair-gcd.cpp", title: "从倍数的计数还原精确计数", note: [时间 $O(n + M log M)$，空间 $O(M)$])
]
#usage[`auto f = pairGcd({2,4,4}, 4);` 得到 `f[2] == 2`、`f[4] == 1`。`f[d]` 只数下标不同的无序对，同一对不分先后；`f[0]` 不用。]
#warn[不能先把相同的值去重，两个 4 本身就是一对。即使最后要除以 2，计算 $c(c-1)$ 之前也要用 `ll`。]

== 杜教筛：积性函数的前缀和 <sec:math-du>

只需要求一个很大的 $n$ 的前缀和时，不必筛到 $n$。以欧拉函数为例：对每个 $k$ 都有 $sum_(d divides k) phi(d) = k$。把它对 $k = 1, dots, n$ 求和，
再按 $k \/ d$ 重新分组，左边就变成 $sum_(i=1)^n S(floor(n \/ i))$，其中 $S$ 是 $phi$ 的前缀和。莫比乌斯函数用 $sum_(d divides k) mu(d) = [k = 1]$，推导相同。
#idea[左边 $i = 1$ 的项就是 $S(n)$。把其余的项移到右边，用整除分块递归计算。等式右边，欧拉函数是 $n(n+1) \/ 2$，莫比乌斯函数是 1。
不超过某个界 $B$ 的值先用线性筛打表；更大的值算过一次就记下来，重复查询时不必再递归。]
#code-file("/code/number-theory/du-sieve.cpp", title: "同时求欧拉函数与莫比乌斯函数的前缀和", note: [小表大小为 $B$；一次大查询另存 $O(n \/ B)$ 项])
#usage[要先抄 @tpl:sieve 和 `mobius`。`DuSieve d(5); auto [s, t] = d.sum(10);` 得到 32 和 $-1$，即 $sum_(i=1)^10 phi(i) = 32$，$sum_(i=1)^10 mu(i) = -1$。
构造时会重新建立全局的筛表，要求 $B >= 1$。`sum(0)` 返回两个 0；参数是正的 `int`，结果不取模。
$B$ 取最大查询值的 $2 \/ 3$ 次方左右，这时时间约为 $O(n^(2 \/ 3) log n)$，多出的 $log n$ 来自 `map` 查找。]

== Lucas 定理与扩展 Lucas <sec:math-lucas>

$n$ 很大而模数较小时，无法把阶乘打表到 $n$。模数是质数 $p$ 时，把 $n$、$k$ 都写成 $p$ 进制，对每一位分别求组合数再相乘；
只要某一位上 $k$ 的数字比 $n$ 的大，结果就是 0。
#idea[模数 $m$ 是合数时，先把它分解成互质的质数幂 $q = p^e$，对每个 $q$ 分别求出 $C(n, k) mod q$，最后用 CRT 合并。
求 $C(n, k) mod q$ 时，把每个阶乘拆成两部分：其中含有几个因子 $p$，以及去掉所有因子 $p$ 后剩下的部分模 $q$ 的值。
计算后者时，不是 $p$ 的倍数的数按长度 $q$ 分成整块相乘；是 $p$ 的倍数的项各除掉一个 $p$ 后，恰好组成一个更小的阶乘，递归计算即可。
去掉因子 $p$ 之后的部分与 $q$ 互质，才能求逆元做除法。]
#code-file("/code/number-theory/lucas.cpp", title: "大上标组合数对小模数取模", note: [质数模打表 $O(p)$；每个质数幂分别打表])
#usage[要先抄 @tpl:qpow、@tpl:exgcd 和 @sec:trial-factor。`lucas(10, 3, 7)` 返回 1，`exLucas(10, 3, 8)` 返回 0（$C(10, 3) = 120$）。
`n`、`k` 是非负的 `ll`，$k > n$ 时返回 0。`exLucas` 的模数可以是任意正的 `int`，模数为 1 时返回 0；每个质数幂 $q$ 都要小于 `INT_MAX`，
并且能开下长度为 $q + 1$ 的表；两个余数相乘用 `ll`。]
#warn[普通的 Lucas 定理只对质数模数成立，模数是合数时不能直接用。扩展 Lucas 对每个质数幂除了打表，最多再做 $O(log^2 n)$ 次模乘。
如果模数本身是很大的质数，两种方法都要打表到模数那么大，都不适用。]
