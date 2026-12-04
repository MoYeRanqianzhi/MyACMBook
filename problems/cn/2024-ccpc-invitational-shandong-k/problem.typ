#import "/book/theme/theme.typ": *

== 矩阵 <prob:2024-ccpc-invitational-shandong-k>

#problem-info(source: [2024 CCPC 山东邀请赛暨山东省赛 K 题], level: [简单], limits: [1 秒，512 MiB], tags: [构造、唯一性])

#statement[
构造一个 $n times n$ 的整数矩阵，满足三个条件：每个元素都在 1 到 $2n$ 之间；1 到 $2n$ 的每个整数都至少出现一次；任选两行 $x < z$ 和两列 $y < w$，四个交点上的数构成一个子矩形的四个角，在所有这样的选法中，恰好只有一种选法的四个角互不相同。选出的两行、两列都不要求相邻。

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

既然要求「恰好一种」，不妨先把这一种定下来：取右下角的 $2 times 2$ 方块（最后两行、最后两列），在四格里放四个不同的数。
剩下要做的，是让其他所有选法的四个角里都出现重复。

一个子矩形由两行、两列决定，所以分两步排除：

+ *排除前 $n - 2$ 行。* 让前 $n - 2$ 行每一行的所有格子都填同一个数。只要选中了其中一行，这一行上的两个角就相等。
  所以四角互不相同时，选的两行只能是最后两行。
+ *排除前 $n - 2$ 列。* 在最后两行里，让前 $n - 2$ 列的每一列上下两格填同一个数。选中这样一列时，这一列上的两个角相等。
  所以选的两列也只能是最后两列。

这样，四角互不相同的选法只剩右下角那一种。再数一下用到的数：前 $n - 2$ 行各用一个不同的数，共 $n - 2$ 个；
最后两行的前 $n - 2$ 列各用一个不同的数，又是 $n - 2$ 个；右下角 4 个。合计 $(n - 2) + (n - 2) + 4 = 2n$ 个，
让它们分别取 1 到 $2n$，取值范围和「每个数都出现」两个条件也同时满足。所以任何 $n >= 2$ 都有解。

=== 实现要点

行、列下标从 0 开始，记 $b = n - 2$。前 $b$ 行的第 $i$ 行填 $i + 1$；最后两行的第 $j$ 列（$j < b$）填 $b + j + 1$；
右下角四格按行依次填 $2b + 1$ 到 $2b + 4$。$n = 2$ 时前两部分都是空的，整个矩阵就是 1 到 4，不用单独处理。
每个格子算出来就直接输出，不需要存下整个矩阵。

#code-file("/problems/cn/2024-ccpc-invitational-shandong-k/sol.cpp", title: "参考程序", note: [时间 $O(n^2)$])

=== 收获

构造「恰好一个方案满足条件」时，先选定要保留的那个方案，再让其余方案成批地失效。
这里每一行、每一列都只用一种数，一次就排除了所有经过它的选法，比逐个检查子矩形容易证明得多。
