#import "/book/theme/theme.typ": *

== 矩阵 <prob:2024-ccpc-invitational-shandong-k>

#problem-info(source: [2024 CCPC 山东邀请赛暨山东省赛 K 题], level: [简单], limits: [1 秒，512 MiB], tags: [构造、唯一性])

#statement[
构造一个 $n times n$ 的整数矩阵。元素必须在 1 到 $2n$ 之间，且这些整数每个都至少出现一次。在所有两行 $x<z$、两列 $y<w$ 的选择中，必须恰有一种选择使行列交出的四个角互不相同。两行或两列不必相邻。

*输入：* 只有一组数据，一行一个整数 $n$（$2 <= n <= 50$）。

*输出：* 如果有解，先输出一行 `Yes`，再输出 $n$ 行，每行 $n$ 个以单个空格分隔的整数，表示任意一个合法矩阵。无解则只输出一行 `No`。

#block(breakable: false)[
#ftable(columns: (1fr, 1fr), header: ([样例输入], [样例输出]),
  table.cell(align: top)[
    #set text(font: font-mono, size: size-code)
    #set par(leading: 0.25em)
    2
  ],
  table.cell(align: top)[
    #set text(font: font-mono, size: size-code)
    #set par(leading: 0.25em)
    Yes \
    1 2 \
    3 4
  ],
)
]
#block(breakable: false)[
#ftable(columns: (1fr, 1fr), header: ([样例输入], [样例输出]),
  table.cell(align: top)[
    #set text(font: font-mono, size: size-code)
    #set par(leading: 0.25em)
    3
  ],
  table.cell(align: top)[
    #set text(font: font-mono, size: size-code)
    #set par(leading: 0.25em)
    Yes \
    3 2 6 \
    4 3 3 \
    3 1 5
  ],
)
]
]

=== 思路

先指定右下角的 $2 times 2$ 小方块为唯一的答案，给它的四格预留四个不同的数。困难在于如何填剩下的格子，才不会意外造出第二种选法。

先排除不想要的行：让前 $n-2$ 行各自只用一个数。只要选中其中一行，该行的左右两角就相同。于是两行只能是最后两行。再排除不想要的列：在这两行里，让前 $n-2$ 列每列的上下两格相同。这样两列也只能是最后两列。留下的四个角正好是预先指定的四格。

前面的常数行用 $n-2$ 个不同的数，接下来的等值列另用 $n-2$ 个，右下角再用 4 个。三部分共用 $(n-2)+(n-2)+4=2n$ 个数，恰好连数值范围和覆盖条件也一起满足了。

=== 实现要点

行、列下标从 0 开始。令 $b=n-2$，常数行用 1 到 $b$，等值列用 $b+1$ 到 $2b$，末尾四格按行依次填入剩下的数。$n=2$ 时前两部分为空，不用另写分支。边计算边输出，只用 $O(1)$ 额外空间；$O(n^2)$ 时间与输出规模相同。

#code-file("/problems/cn/2024-ccpc-invitational-shandong-k/sol.cpp", title: "参考程序", note: [时间 $O(n^2)$])

=== 收获

要求「恰好一种」时，先选定要保留的方案，再为其它方案安排必然相等的两格。这样证明唯一性只需排除整类选择，而不必逐个检查所有矩形。
