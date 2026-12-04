#import "/book/theme/theme.typ": *

== 奇怪的上取整 <prob:2024-ccpc-harbin-m>

#problem-info(source: [2024 CCPC 哈尔滨站 M 题], level: [简单], limits: [1 秒，1024 MiB], tags: [约数枚举、分段求和])

#statement[
函数 $f(a, b)$ 这样计算：从 $b$ 开始往下依次检查整数 $b, b - 1, dots, 2$，遇到第一个能整除 $a$ 的整数 $d$ 时，立即返回 $a \/ d$；如果这些整数都不能整除 $a$，就返回 $a$。给定 $n$，求 $sum_(i=1)^n f(n, i)$。

*输入：* 第一行是测试组数 $T$（$1 <= T <= 10^3$）。接下来每组一行，一个正整数 $n$（$1 <= n <= 10^9$）。

*输出：* 每组一行，输出所求的和，不取模。

#block(breakable: false)[
#ftable(columns: (1fr, 1fr), header: ([样例输入], [样例输出]),
  table.cell(align: top)[
    #set text(font: font-mono, size: size-code)
    #set par(leading: 0.25em)
    3 \
    5 \
    451 \
    114514
  ],
  table.cell(align: top)[
    #set text(font: font-mono, size: size-code)
    #set par(leading: 0.25em)
    21 \
    10251 \
    7075858
  ],
)
]
]

=== 思路

$n$ 可达 $10^9$，逐个计算 $f(n, i)$ 太慢，要找出 $f(n, i)$ 随 $i$ 变化的规律。

先把规则说得简单一些。$f(n, i)$ 从 $i$ 往下找，找到的是*不超过 $i$ 的最大的 $n$ 的约数* $d$，然后返回 $n \/ d$。
如果 $2$ 到 $i$ 之间没有约数，题目规定返回 $n$，这正好相当于找到了约数 $d = 1$。所以统一地说：
$f(n, i) = n \/ d$，其中 $d$ 是不超过 $i$ 的最大约数。

把 $n$ 的全部约数从小到大排成 $d_1 = 1 < d_2 < dots < d_k = n$。当 $i$ 在两个相邻约数之间，即 $d_j <= i < d_(j+1)$ 时，
不超过 $i$ 的最大约数都是 $d_j$，所以这一段的 $f$ 值全都等于 $n \/ d_j$。这一段共有 $d_(j+1) - d_j$ 个 $i$，贡献
$ (d_(j+1) - d_j) dot n / d_j. $
最后一段从 $d_k = n$ 到 $i = n$，只有一项。在约数表末尾补一个 $d_(k+1) = n + 1$ 作为右边界，所有段就能用同一个公式计算。
答案是所有段的贡献之和。

例如 $n = 5$，约数是 1 和 5，补上 6。$i = 1$ 到 4 这一段的 $f$ 值都是 $5 \/ 1 = 5$，共 4 项；$i = 5$ 这一段是 $5 \/ 5 = 1$。
总和是 $4 times 5 + 1 times 1 = 21$，与样例一致。

=== 实现要点

- 求全部约数：枚举 $d$ 从 1 到 $sqrt(n)$，$d$ 整除 $n$ 时同时得到 $d$ 和 $n \/ d$ 两个约数。$n$ 是完全平方数时，
  $d = sqrt(n)$ 和 $n \/ d$ 相同，只加一次。然后排序。
- 每组数据枚举约 $3.2 times 10^4$ 次，$T = 1000$ 组共约 $3 times 10^7$ 次，1 秒内足够。
- 答案最大约为 $n^2 = 10^18$，要用 `long long`。代码里 `n` 和约数都声明为 `ll`，乘法不会溢出。

#code-file("/problems/cn/2024-ccpc-harbin-m/sol.cpp", title: "参考程序", note: [每组 $O(sqrt(n))$])

=== 收获

求 $sum_(i=1)^n g(i)$ 而 $n$ 很大时，不要只想着把单项算快，先看 $g(i)$ 在哪些位置才会改变。
如果它只在少数位置（这里是 $n$ 的约数）改变，就把求和拆成若干段，每段的值相同，用「段长乘以值」一次算出。
@sec:math-blocks 的整除分块按 $floor(n \/ i)$ 分段，也是同一个想法。
