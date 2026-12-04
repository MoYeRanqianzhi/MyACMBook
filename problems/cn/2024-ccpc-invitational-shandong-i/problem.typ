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

不必真的去搬动字符。把字符串首尾相接围成一个环，左移一次只是把读串的起点沿环往后挪一格，字符在环上的顺序始终不变。
所以每一种移动结果都对应环上的一个切口：切口右边的字符成为新串的第一个字符，切口左边的字符成为最后一个字符。

下标从 0 开始。左移 $d$ 次后，新串的第一个字符是 `s[d]`，最后一个字符是它在环上的前一个字符。左移 $n$ 次又回到原串，
所以只要按 $d = 0, 1, dots, n - 1$ 的顺序逐个检查，第一个让这两个字符相等的 $d$ 就是答案；都不相等时输出 $-1$。
例如 `helloccpc` 的两个 `l` 在下标 2 和 3，从它们之间切开得到 `loccpchel`，首尾都是 `l`，答案是 3。

=== 实现要点

$d = 0$ 时，前一个字符在下标 $n - 1$，不能写成 `s[d - 1]`。代码统一写成 `s[(d + n - 1) % n]`，就不用单独处理这种情况。
$n = 1$ 时首尾是同一个字符，这个写法也会正确地给出 0。

#code-file("/problems/cn/2024-ccpc-invitational-shandong-i/sol.cpp", title: "参考程序", note: [时间 $O(n)$])

=== 收获

循环移位不必真的移动元素。如果只关心移位后某几个位置上的值，把这些位置换算回原来的下标即可，
这样就省去了每次复制整个序列的 $O(n)$ 开销。
