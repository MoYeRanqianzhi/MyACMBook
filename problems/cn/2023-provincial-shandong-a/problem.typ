#import "/book/theme/theme.typ": *

== 订单 <prob:2023-provincial-shandong-a>

#problem-info(source: [2023 山东省大学生程序设计竞赛 A 题], level: [签到], limits: [1 秒，1024 MiB], tags: [截止日期、前缀判定])

#statement[
工厂在第 1 天开工前没有存货，每天能生产 $k$ 件货物。它已经收到 $n$ 笔订单，第 $i$ 笔要求在第 $a_i$ 天结束时交付 $b_i$ 件。货物可以留到以后使用。问能否按时完成全部订单。

*输入：* 第一行是组数 $T$（$1 <= T <= 100$）。每组先给出一行 $n,k$，再给出 $n$ 行，每行两个整数 $a_i,b_i$。其中 $1 <= n <= 100$，$1 <= k,a_i,b_i <= 10^9$。

*输出：* 每组一行，可以按时交付就输出 `Yes`，否则输出 `No`。

#block(breakable: false)[
#ftable(columns: (1fr, 1fr), header: ([样例输入], [样例输出]),
  table.cell(align: top)[
    #set text(font: font-mono, size: size-code)
    #set par(leading: 0.25em)
    2 \
    4 5 \
    6 12 \
    1 3 \
    6 15 \
    8 1 \
    3 100 \
    3 200 \
    4 300 \
    6 100
  ],
  table.cell(align: top)[
    #set text(font: font-mono, size: size-code)
    #set par(leading: 0.25em)
    Yes \
    No
  ],
)
]
]

=== 思路

最后一天产量够，不代表中途一定能交货。例如每天产 1 件，某笔订单在第 1 天就要 2 件，之后再多的空闲日期也补不了这个缺口。反过来，没有交货的日子只会增加库存，不必逐日模拟。

将订单按交货日从早到晚排序。每读到一笔，就把它的数量加入累计需求 $S$。若交货日是 $d$，截至当晚至多能生产 $k d$ 件，因此 $S>k d$ 时一定失败。这个条件也是充分的：让工厂每天按产能生产，交完这笔订单后恰好还剩 $k d-S$ 件。每次交货后这个数都非负，就能依次完成所有订单。

=== 实现要点

同一天的订单可以用任意顺序处理：它们的累计需求只增不减，最后一笔通过就代表当天全部通过。先读完本组再检查，提前判否时才不会留下本组的输入。$k d$ 可能达到 $10^18$，乘法和累计需求都要用 `ll`。排序需要 $O(n log n)$ 时间，存放订单需要 $O(n)$ 空间。

#code-file("/problems/cn/2023-provincial-shandong-a/sol.cpp", title: "参考程序", note: [时间 $O(n log n)$])

=== 收获

遇到可以提前积累的资源，把每个截止日期之前的总需求与总供给比较。只要资源可以留存并且各种订单消耗的是同一种资源，就不用安排每一天的生产计划。
