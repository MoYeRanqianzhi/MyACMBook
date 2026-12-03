#import "../theme/theme.typ": *

= 数论

本章的余数默认取在 $[0,m)$ 内，模数为正。先判断题目需要的是整除、同余还是整数的精确值：取模后仍能做加法和乘法，却不一定还能做除法。用 `int` 下标建表时，上界须小于 `INT_MAX`，并留足内存。

== 快速幂与阶乘表 <tpl:qpow>

指数很大时，把指数按二进制拆开。底数每轮平方一次，当前位为 1 时才把它乘进答案。
#code-file("/code/number-theory/qpow.cpp", prefix: "qpow", title: "快速幂、阶乘与逆阶乘", note: [快速幂时间 $O(log (b+2))$，辅助空间 $O(1)$])
#usage[`qpow(3, 4, 10)` 返回 1。指数非负，模数至少为 2，不必是质数；负底数先化为非负余数。要求两个余数相乘不超过 `long long`。后半段专用于质数 `MOD`。先调 `initComb(N)`，要求 $0 <= N < "MOD"$，建表耗时 $O(N+log "MOD")$、占 $O(N+1)$ 空间。`C(n,k)` 的上标须在 `0..N` 内，$k$ 不在 `0..n` 内返回 0。例如 `initComb(8); C(8, 2);` 得到 28。]

== 让整数自己取模 <tpl:mint>

一个式子里有多次加减乘除时，用同一种 `Mint` 存各项，不用每算一步就手写一次 `%`。
#code-file("/code/number-theory/mint.cpp", prefix: "mint", title: "模整数", note: [加减乘 $O(1)$，除法 $O(log M)$])
#usage[`Mint x = -1; x += 3;` 后 `x.v` 为 2。`x.pow(0)` 得到 1，`x / 2` 得到 1；`pow` 的指数不能为负。输入输出与普通整数一样。]
#warn[只做加减乘可以用合数模数。这个实现用 `int` 相加，要求 $2(M-1)$ 不超过 `INT_MAX`，乘积用 `long long`。`inv()` 和除法另要求 $M$ 为质数、除数不为 0；它们不会报告无逆元。]

== 最大公因数、线性同余与逆元 <tpl:exgcd>

`gcd(a,b)` 只给最大公因数。若还要求出满足 $a x+b y=gcd(a,b)$ 的一组整数 $x,y$，或题目要求在合数模数下做除法，就用扩展欧几里得算法。
#idea[先对 $b$ 和 $a mod b$ 求解，再把余数换回 $a-floor(a/b)b$，就能倒推出上一层的系数。对于 $a x equiv c (mod m)$，令 $g=gcd(a,m)$；只有 $g$ 整除 $c$ 时才有解。此时三项同除以 $g$，就可以对系数求逆。]
#code-file("/code/number-theory/exgcd.cpp", prefix: "exgcd", title: "裴蜀系数、逆元与同余合并", note: [单次求逆 $O(log (m+1))$])
#usage[`ll x, y; ll d = exgcd(30, 18, x, y);` 返回 6，且 `30*x + 18*y == 6`。直接调 `exgcd` 时传非负 `ll`。`invMod(-3, 7)` 返回 2；模数可为任意正 `ll`，无逆元返回 `-1`，模 1 返回 0。`crt` 的参数见 @sec:math-crt。]

=== 线性求一段逆元

在同一质数 $p$ 下要用 $1$ 到 $n$ 的所有逆元时，不必做 $n$ 次快速幂。由 $p=floor(p/i)i+(p mod i)$，把等式移项，便可用较小余数的逆元推出 $i$ 的逆元。
#code-file("/code/number-theory/inverse-table.cpp", title: "连续整数的逆元", note: [时间、空间均为 $O(n+1)$])
#usage[`auto v = inverseTable(6, 7);`，`v[3]` 为 5。要求 $0 <= n < p$，`p` 为 `int` 质数；下标 0 是占位，不是 0 的逆元。]

=== 例题：绕圈找座位

来源：2020 年 AtCoder Beginner Contest，E 题《Throne》。输入组数 $T <= 100$，每组给座位数 $2 <= n <= 10^9$、初始座位 $1 <= s < n$、每次顺时针走的步长 $1 <= k <= 10^9$。座位编号从 0 开始，求第一次到达 0 所需的移动次数，到不了输出 `-1`。
#idea[走 $x$ 次后的位置是 $(s+k x) mod n$。令 $g=gcd(k,n)$，先判 $g$ 是否整除 $s$，再解约分后的同余式。所有解相差 $n/g$ 的倍数，所以逆元算出的最小非负余数就是第一次。]
#code-file("/code/number-theory/ex-throne.cpp", title: "把环上的步数还原为同余方程", note: [每组 $O(log n)$，栈空间 $O(log n)$])
#tip[求第一次重合，先写出两个位置相等的同余式，不要从起点逐步模拟。]

== 筛质数、欧拉函数与莫比乌斯函数 <tpl:sieve>

如果许多询问共用一个上界，可以先筛出每个数的最小质因子，同时算出有多少个正整数不超过它且与它互质。线性筛中，每个合数只由它的最小质因子乘上剩余部分产生。
#code-file("/code/number-theory/sieve.cpp", prefix: "sieve", title: "最小质因子与欧拉函数", note: [时间、空间均为 $O(n+1)$])
#usage[`sieve(12);` 会覆盖旧表。`primes` 按升序存质数，`minp[12]` 为 2；`phi[12]` 为 4，表示 `1..12` 中与 12 互质的数有 4 个。下标 0 占位，`phi[1]` 为 1。]

只问是不是质数时，埃氏筛用位表就够。还要做反演时，用 `minp` 推出 $mu$：$mu(1)=1$，能被某个质数的平方整除时为 0，其余数每除去一个质因子就变一次号。
#code-file("/code/number-theory/prime-tables.cpp", title: "埃氏筛与莫比乌斯函数", note: [埃氏筛 $O(n log log (n+3))$，求 $mu$ 为 $O(n+1)$])
#usage[`auto p = eratosthenes(12);` 得到下标 `0..12` 的判质表。`sieve(12); auto u = mobius(minp);` 得到 `u[6] == 1`、`u[12] == 0`。两张表都不用取模。]

=== 例题：两两互质还是整体互质

来源：2020 年 AtCoder Beginner Contest，E 题《Coprime》。输入 $2 <= n <= 10^6$ 和 $n$ 个 `1..1000000` 的数。若任意两数互质，输出 `pairwise coprime`；否则若整体最大公因数是 1，输出 `setwise coprime`；其余输出 `not coprime`。
#idea[不必枚举数对。如果两个数有共同质因子，第二次遇到这个质因子就能发现。先筛出最小质因子，再逐个分解；同一个数里的重复因子只记一次。同时维护所有数的最大公因数，就能区分后两种情况。]
#code-file("/code/number-theory/ex-coprime.cpp", title: "按质因子检查冲突", note: [$A=max a_i$，时间 $O(A log log (A+3)+n log (A+1))$])
#tip[把「任意两项是否冲突」改为统计「是否有一种因子被两项共用」。这里用 $O(A+n)$ 空间换掉了数对枚举。]

== 质因数分解、约数个数与约数和 <sec:trial-factor>

只分解少数正整数时，从小到大试除即可。若原数的分解中 $p$ 的指数为 $e$，它的约数就可以独立选取 $0$ 到 $e$ 个因子 $p$：约数个数乘上 $e+1$，约数和乘上 $1+p+ dots +p^e$。
#code-file("/code/number-theory/trial-factor.cpp", title: "试除与约数统计", note: [时间 $O(sqrt(n))$，空间 $O(log (n+1))$])
#usage[`trialFactor(12)` 依次给出 `(2,2)`、`(3,1)`；`divisorStats(12)` 返回 `{6,28}`。输入 1 得到空分解，两个统计值都是 1。不取模，要求约数和能用 `ll` 表示。]

== 中国剩余定理与扩展 CRT <sec:math-crt>

给出若干对「余数、模数」，求同时满足所有同余式的整数。模数两两互质时，中国剩余定理保证总有解，周期是各模数之积；不互质也可用 @tpl:exgcd 的 `crt` 逐条合并。
#idea[已有解写作 $R+M k$。加入 $x equiv r (mod m)$ 时，只需解 $M k equiv r-R (mod m)$。设 $g=gcd(M,m)$，若 $g$ 不整除差则矛盾；否则新周期为 $M(m/g)$。每合并一条同余式，只需求一次裴蜀系数。]
#usage[`crt({2, 4}, {6, 8})` 返回 `{20,24}`，即所有解为 $20+24k$。两个数组等长，余数可负，模数为正，所有模数的最小公倍数不能超过 `LLONG_MAX`。无解返回 `{-1,-1}`，空方程组返回 `{0,1}`。]

== 大整数判质与随机分解 <tpl:pollard>

单个数接近 64 位上限时，试除到平方根太慢。先用 Miller-Rabin 判质，只对合数运行 Pollard-Rho。
#idea[把奇数 $n$ 的 $n-1$ 拆成奇数乘 2 的幂。对每个底数先算奇数次幂，再反复平方，检查余数链能否符合质数的必要条件。代码的七个固定底数用于 64 位无符号整数。分解时，两条速度不同的轨迹可能先在某个质因子下相遇；取差和 $n$ 的最大公因数就有机会找到因子。按随机映射估算，找到小质因子 $p$ 约需 $sqrt(p)$ 步，不是最坏用时保证。]
#code-file("/code/number-theory/pollard.cpp", prefix: "pollard", title: "Miller-Rabin 与 Pollard-Rho", note: [判质 $O(log n)$ 次模乘，分解用时依赖最小质因子])
#usage[`isPrime(1)` 为假；`factorize(84)` 返回排序后的 `{2,2,3,7}`。输入是正 `u64`，1 返回空数组。只在已知是合数时直接调 `pollard`。`mulMod` 用 128 位乘积，不要求乘积装进 `ll`。]
#warn[批量取最大公因数得到 $n$ 并不表示 $n$ 是质数：这一批里可能撞到了不同因子，也可能两条轨迹完全相遇。模板会退回逐步检查，必要时换轨迹重来。]

== 离散对数：BSGS 与扩展 BSGS <sec:math-bsgs>

题目给出 $a,b,m$，要求使 $a^x equiv b (mod m)$ 的最小非负整数 $x$。当 $a$ 与 $m$ 互质时，取步长 $s=ceil(sqrt(m))$，把 $x$ 写成 $i s+j$。存下小步 $a^j$，再让目标每次乘上 $a^(-s)$ 查表。
#idea[不互质时，从 $k a^x equiv b (mod m)$ 开始，初值 $k=1$。先试 $x=0$；否则可以拿走一个 $a$，把 $b$ 与模数同时除以 $g=gcd(a,m)$，并将 $k$ 乘以 $a/g$。不能整除就无解。直到 $a$ 与模数互质，令目标为 $b k^(-1)$，再用小步表。小步表给出的是剩余指数，最终答案还要加上已经拿走的 $a$ 的个数。]
#code-file("/code/number-theory/discrete-log.cpp", title: "最小非负离散对数", note: [期望时间、空间 $O(sqrt(m))$])
#usage[先抄 @tpl:exgcd。`discreteLog(2, 4, 8)` 为 2，`discreteLog(2, 3, 8)` 为 `-1`。任意正 `int` 模数均可，两个余数相乘用 `ll`。指数从 0 开始，约定零次幂为 1。]

== 原根与乘法阶 <sec:math-order>

重复乘同一个数，问多久第一次回到 1，就是求乘法阶。对与 $m$ 互质的 $a$，阶整除 $phi(m)$；从这个上界逐个试删质因子，只要幂仍是 1 就能删。
#code-file("/code/number-theory/order.cpp", title: "乘法阶与最小原根", note: [试除分解；每试一个幂用 $O(log m)$ 次模乘])
#usage[先抄 @sec:trial-factor 和 @tpl:qpow。`order(2, 7)` 为 3；要求 $m >= 2$ 为 `int`，$0 <= a < m$ 且互质。`primitiveRoot(7)` 返回 3；它从小到大枚举余数，找不到阶等于 $phi(m)$ 的元素返回 `-1`，例如模 8。找不到时会试到 $m-1$，最坏时间为 $O(m log^2 m)$，不适合在很大的合数模数上盲目枚举。]

== 整除分块 <sec:math-blocks>

要求很多个 $floor(n/i)$ 的和时，不要逐项算。设左端点 $l$ 处的商为 $q$，商不变的最远右端点就是 $floor(n/q)$。小下标只有约 $sqrt(n)$ 个，剩下的小商也只有约 $sqrt(n)$ 种。
#code-file("/code/number-theory/divisor-blocks.cpp", title: "商相同的闭区间与互质数对", note: [单商 $O(sqrt(n))$，双商 $O(sqrt(n)+sqrt(m))$])
#usage[`floorSum(4)` 是 `4/1 + 4/2 + 4/3 + 4/4` 的整数结果 8。`n` 和 `m` 是非负 `int`，空范围返回 0。若 $n/l$ 和 $m/l$ 都要保持不变，分别求出它们所在块的右端点，取较小的那个。`coprimePairs` 需要的前缀和见 @sec:math-mobius。]

== 莫比乌斯反演 <sec:math-mobius>

题目容易统计「被 $d$ 整除」，却要问「恰好等于 $d$」，可用反演把重复贡献消掉。关键是一个数所有约数的 $mu$ 之和只有在这个数为 1 时才是 1，其余为 0。下表的下标取 `1..N`；第二行对这个范围内 $n$ 的所有倍数 $j$ 求和。
#ftable(columns: (1fr, 1fr), header: ([已知的和], [恢复原函数]),
  [$F(n)=sum_(d divides n) f(d)$], [$f(n)=sum_(d divides n) mu(d) F(n/d)$],
  [$G(n)=sum_(n divides j) f(j)$], [$f(n)=sum_(n divides j) mu(j/n) G(j)$],
)
#usage[数 $1 <= x <= n, 1 <= y <= m$ 的有序互质数对：每个公因子 $d$ 贡献 $mu(d) floor(n/d) floor(m/d)$。`sieve(4); auto u = mobius(minp); vector<ll> s(5); partial_sum(all(u), s.begin());` 此时 `coprimePairs(3, 4, s)` 为 9。下标 0 的前缀和必须是 0。]

== 杜教筛：积性函数的前缀和 <sec:math-du>

只问很大 $n$ 的前缀和时，不必筛到 $n$。把约数恒等式 $sum_(d divides k) phi(d)=k$ 或 $sum_(d divides k) mu(d)=[k=1]$ 对 $k=1..n$ 求和。按倍数重新计数，左边都是 $sum_(i=1)^n S(floor(n/i))$，其中 $S$ 是待求的前缀和。
#idea[把 $i=1$ 的项 $S(n)$ 留在左边，其余项整除分块后递归计算。右边分别是 $n(n+1)/2$ 和 1。先打小表，再记住每个大商，重复查询不必重新递归。]
#code-file("/code/number-theory/du-sieve.cpp", title: "同时求欧拉函数与莫比乌斯函数的前缀和", note: [小表 $B$，单个大查询额外存 $O(n/B)$ 项])
#usage[先抄 @tpl:sieve 和 `mobius`。`DuSieve d(5); auto [s, t] = d.sum(10);` 得到 32 和 $-1$。构造会覆盖全局筛表，要求 $B >= 1$。`sum(0)` 返回两个 0；正参数为 `int`，不取模。按最大查询取 $B$ 约为 $n^(2/3)$，含有序表查找的时间上界为 $O(n^(2/3) log(n+1))$。]

== Lucas 定理与扩展 Lucas <sec:math-lucas>

$n$ 很大而模数较小时，不能打表到 $n$。质数模 $p$ 下，把 $n,k$ 写成 $p$ 进制，逐位求组合数再相乘；某位的下标比上标大，整项就是 0。
#idea[合数模 $m$ 时先分解为互质的质数幂 $q=p^e$。对每个阶乘分别算出 $p$ 的指数和去尽 $p$ 的部分。后者把非 $p$ 倍数按长度 $q$ 整块相乘；余下的倍数每项除去一个 $p$，就变成更小的阶乘。只对去尽 $p$ 的部分做除法，最后用 CRT 拼回各个余数。]
#code-file("/code/number-theory/lucas.cpp", title: "大上标组合数对小模数取模", note: [质数模打表 $O(p)$；质数幂逐个打表])
#usage[先抄 @tpl:qpow、@tpl:exgcd 和 @sec:trial-factor。`lucas(10, 3, 7)` 为 1，`exLucas(10, 3, 8)` 为 0。`n,k` 为非负 `ll`，$k>n$ 返回 0。`exLucas` 接受正 `int` 模数，模 1 返回 0；每个质数幂 $q$ 都须小于 `INT_MAX`，并能开长度 $q+1$ 的表，两个余数相乘用 `ll`。]
#warn[普通 Lucas 的逐位公式只适用于质数模，换成合数模就不成立。扩展版每个质数幂除打表外至多做 $O(log^2(n+2))$ 次模乘；若模数本身是很大的质数，这两种打表法都不合适。]
