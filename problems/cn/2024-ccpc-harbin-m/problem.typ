#import "/book/theme/theme.typ": *

== 奇怪的上取整 <prob:2024-ccpc-harbin-m>

#problem-info(source: [2024 CCPC 哈尔滨站 M 题], level: [简单], limits: [1 秒，1024 MiB], tags: [约数枚举、分段求和])

#statement[
函数 $f(a,b)$ 从 $b$ 开始向下枚举整数，依次检查 $b,b-1,dots,2$。如果当前整数 $d$ 整除 $a$，就立即返回 $a/d$；如果都不整除，就返回 $a$。给定 $n$，求 $sum_(i=1)^n f(n,i)$。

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

即使能在常数时间内算一次函数，也不能逐个遍历十亿个 $i$。先问一个更小的问题：$i$ 增加 1，函数值什么时候才会改变？枚举遇到的第一个约数，就是不超过 $i$ 的最大约数。把 1 也算作约数，找不到更大的约数时就会返回 $n/1$，与题目规定相同。

把 $n$ 的约数升序排列。如果 $d,e$ 是相邻的两个约数，那么对 $d <= i < e$，函数找到的都是 $d$。这段共有 $e-d$ 项，贡献为 $(e-d)(n/d)$。例如 $n=5$ 的约数为 1、5；前四项都是 5，最后一项是 1，和为 21。为统一最后一段，在约数表末尾补上只作右边界的 $n+1$。

=== 实现要点

枚举 $1 <= d <= sqrt(n)$。一旦 $d$ 整除 $n$，就同时找到了 $d$ 和 $n/d$；完全平方数的平方根只加入一次。若有 $k$ 个约数，枚举、排序和求和共需 $O(sqrt(n)+k log k)$ 时间、$O(k)$ 空间。答案至多为 $n^2$，须在乘法前就使用 `ll`。

#code-file("/problems/cn/2024-ccpc-harbin-m/sol.cpp", title: "参考程序", note: [时间 $O(sqrt(n) + k log k)$])

=== 收获

求和时不要只想着加快单项计算。先找出答案改变的位置；如果变化只发生在约数处，长达十亿项的和也能缩成一张很短的分段表。
