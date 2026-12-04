#import "/book/theme/theme.typ": *

== 合力挖隧道 <prob:2020-nwerc-j>

#problem-info(source: [2020 ICPC 西北欧区域赛 J 题], level: [较难], limits: [公开赛 4 秒，1024 MB], tags: [深度优先搜索、图的分隔])

_Joint Excavation_，Timon Knigge。英文题面与中译均采用 CC BY-SA 3.0 许可。

#statement(lang: "en", label: "原文")[
#align(center + horizon)[#image("illustration.jpg", height: 16mm) #h(0.6em) _Mole by Ahmad Kanbar, Unsplash_]

The mole family recently decided to dig a new tunnel network. The layout, which has already been decided, consists of chambers and bidirectional tunnels connecting them, forming a connected graph. Mother mole wants to use the opportunity to teach her two mole kids how to dig a tunnel network.

As an initial quick demonstration, mother mole is going to start by digging out a few of the chambers and tunnels, in the form of a non-self-intersecting path in the planned tunnel network. She will then divide the remaining chambers between the two mole kids, making sure that each mole kid has to dig out the same number of chambers, or else one of the mole kids will become sad. (The tunnels are much easier to dig out, and thus of no concern.) The kids may work on their assigned chambers in any order they like.

Since the mole kids do not have much experience with digging tunnel networks, mother mole realises one issue with her plan: if there is a tunnel between a pair of chambers that are assigned to different mole kids, there is a risk of an accident during the excavation of that tunnel if the other mole kid happens to be digging in the connecting chamber at the same time.

Help mother mole decide which path to use for her initial demonstration, and how to divide the remaining chambers evenly, so that no tunnel connects a pair of chambers assigned to different mole kids. The initial path must consist of at least one chamber and must not visit a chamber more than once.

*Input*

The input consists of:

- One line with two integers $c$ and $t$ ($1 <= c <= 2 dot.op 10^5$, $0 <= t <= 2 dot.op 10^5$), the number of chambers and tunnels in the planned tunnel network.
- $t$ lines, each containing two integers $a$ and $b$ ($1 <= a,b <= c$, $a != b$), describing a bidirectional tunnel between chambers $a$ and $b$.

The chambers are numbered from $1$ to $c$. There is at most one tunnel between any pair of chambers, and there exists a path in the network between any pair of chambers.

*Output*

First output two integers $p$ and $s$, the number of chambers on the path in mother mole's initial demonstration and the number of chambers each mole kid has to dig out. Then output a line containing the $p$ chambers in mother mole's initial path, in the order that she digs them out. Then output two more lines, each containing the $s$ chambers that the respective mole kid has to dig out, in any order.

The input is chosen such that there exists at least one valid solution. If there are multiple valid solutions, you may output any one of them.
]

#statement(label: "译文")[
配图：《鼹鼠》，Ahmad Kanbar 摄，Unsplash。

鼹鼠一家最近决定挖一个新的隧道网。已经设计好的隧道网由洞室和双向隧道构成，整张图连通。鼹鼠妈妈想借此教两个孩子挖隧道。

妈妈准备先做个简短的示范，沿设计图里一条不经过重复洞室的路径挖出几个洞室和相连的隧道。然后，她要把剩余洞室平分给两个孩子，否则其中一个孩子会伤心。（隧道比洞室容易挖得多，无须考虑它们的工作量。）孩子们可以按任意顺序挖自己分到的洞室。

孩子们经验不足，妈妈意识到一个问题：若有一条隧道连接分别分给两个孩子的洞室，一个孩子挖这条隧道时，如果另一个正好在另一头的洞室里工作，就可能发生事故。

请帮妈妈选择示范路径，并平分剩余洞室，使任何隧道都不会把两个分属不同孩子的洞室连在一起。示范路径至少要包含一个洞室，且不能重复经过同一洞室。

*输入*　第一行是两个整数 $c,t$（$1 <= c <= 2 times 10^5$，$0 <= t <= 2 times 10^5$），分别表示设计图中的洞室数和隧道数。接下来 $t$ 行，每行两个整数 $a,b$（$1 <= a,b <= c$，$a != b$），表示洞室 $a,b$ 之间有一条双向隧道。洞室编号为 1 到 $c$。任意两个洞室之间至多有一条直接相连的隧道；任意两个洞室之间都有路径。

*输出*　先输出两个整数 $p,s$，分别表示示范路径上的洞室数和每个孩子要挖的洞室数。下一行依照开挖顺序输出路径上的 $p$ 个洞室。再输出两行，每行列出一个孩子要挖的 $s$ 个洞室，顺序不限。保证至少有一种可行方案；若有多解，输出任意一种即可。
]

#block(breakable: false)[
#ftable(columns: (auto, 1fr, 1fr, 1fr), header: ([], [样例 1], [样例 2], [样例 3]),
  [输入], [`3 2` \
`3 1` \
`2 1`], [`4 3` \
`1 3` \
`2 3` \
`3 4`], [`7 7` \
`1 2` \
`2 3` \
`4 2` \
`2 5` \
`4 5` \
`6 7` \
`7 2`],
  [输出], [`3 0` \
`3 1 2`], [`2 1` \
`3 4` \
`2` \
`1`], [`3 2` \
`5 2 7` \
`6 1` \
`3 4`],
)
]

样例 1 中 $s=0$，输出末尾的两个空行分别表示两个孩子的洞室列表。

=== 题意简述
从连通无向图中取出一条非空简单路径。将剩余结点分为等大的两组，使两组之间没有边，输出任意一种方案。

=== 思路
难点不是把结点数一分为二，而是分完后两组之间不能有边。与其先猜妈妈的路径，不如找一个过程，让两组从头到尾都没有边相连，再挑它们恰好等大的那一刻。

考虑 @sec:graph-search 的深度优先搜索。把结点按状态分成三类：还没访问的归孩子甲，已经退栈的归孩子乙，正在访问的留给妈妈。每次只沿栈顶的一条边前往未访问结点，因此栈底到栈顶恰是一条无重复结点的路径。一个结点只有在它的所有邻居都已访问后才能退栈，此后未访问的结点只会变少。所以已退栈的结点与未访问的结点之间绝对没有边，这条性质对非树边也成立。

还差人数相等。设差值为甲的结点数减去乙的结点数。搜索开始前它是 $c$；每次入栈，甲少一个，每次退栈，乙多一个，两种动作都使差值恰好减 1。完整的 DFS 共有 $2c$ 个这样的动作，所以做完第 $c$ 个动作时差值正好是 0。图是连通的，根要到最后一个动作才退栈；停下时根还在，妈妈的路径非空。特别地，$c=1$ 时，根刚入栈就已满足条件。

=== 实现要点
程序用 `path` 模拟递归调用栈。每个结点都有自己的 `nextEdge`：压入孩子之前先把这个下标移到下一条边，回来后就不必从头找。跳过一条已经访问过的边没有改变三个集合，不算作入栈或退栈。不要把一个结点的所有邻居一起压入栈，那样栈中可能同时留着两个兄弟，妈妈就不能照栈的顺序挖下去。

每条边最多从两端各检查一次，最后扫一遍状态就能列出两个孩子各自的洞室。当路径经过全部洞室时，$s=0$，两个孩子的洞室列表各占一个空行。使用显式栈也避免了链形图产生多达 20 万层的递归。

#code-file("/problems/intl/2020-nwerc-j/sol.cpp", title: "参考程序", note: [时间、空间均为 $O(c+t)$])

=== 收获
DFS 不仅能给出一棵搜索树。在搜索的任意时刻，它的调用栈都把已经处理完的部分和还没访问的部分隔开。如果两侧的数量之差从正数变成负数，每步又恰好减 1，那么中途一定有一刻两侧等大。这一刻的调用栈就是所求的分隔路径。
