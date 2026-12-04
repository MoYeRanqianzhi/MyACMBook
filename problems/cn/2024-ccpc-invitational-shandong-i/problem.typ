#import "/book/theme/theme.typ": *

== 左移 <prob:2024-ccpc-invitational-shandong-i>

#problem-info(source: [2024 CCPC 山东邀请赛暨山东省赛 I 题], level: [签到], limits: [1 秒，512 MiB], tags: [循环字符串、下标])

#statement[
给定一个非空字符串。每次左移把第一个字符移到末尾，其余字符的相对顺序不变。至少左移多少次，才能让首尾字符相同？允许不移动。

*输入：* 第一行是测试组数 $T$。每组一行，仅含小写英文字母。串长 $1 <= n <= 5 times 10^5$，所有串的总长度不超过 $5 times 10^5$。

*输出：* 每组一行，输出最少移动次数；若无解，输出 $-1$。

#block(breakable: false)[
#ftable(columns: (1fr, 1fr), header: ([样例输入], [样例输出]),
  table.cell(align: top)[
    #set text(font: font-mono, size: size-code)
    #set par(leading: 0.25em)
    4 \
    helloccpc \
    abcdcba \
    x \
    abc
  ],
  table.cell(align: top)[
    #set text(font: font-mono, size: size-code)
    #set par(leading: 0.25em)
    3 \
    0 \
    0 \
    #text("-1")
  ],
)
]
]

=== 思路

把字符串首尾接起来画成一个环。左移不会改变字符在环上的顺序，只会把读串的起点向前挪一格。因此不必真的搬动字符，只需找一个合适的切口：切口右边是新串的第一个字符，左边是最后一个。

下标从 0 开始。移动 $d$ 次后，首字符来自下标 $d mod n$，尾字符来自它的前一个位置。移动 $n$ 次就回到原串，所以只需按顺序试 $d=0,1,dots,n-1$。遇到相等的一对就能停止，因为更小的次数都已经检查过。例如 `helloccpc` 的两个 `l` 在下标 2 和 3，从下标 3 开始读，恰好让它们分居首尾。

=== 实现要点

当 $d=0$ 时，前一个位置是 $n-1$，不能访问下标 $-1$。若 $n=1$，首尾本就是同一个字符。每个切口只比较一次，除存放输入串外只用 $O(1)$ 空间。

#code-file("/problems/cn/2024-ccpc-invitational-shandong-i/sol.cpp", title: "参考程序", note: [时间 $O(n)$])

=== 收获

循环移动不一定要修改序列。若目标只涉及移动后的几个位置，把它们映回原下标，往往能省去反复复制整个序列的开销。
