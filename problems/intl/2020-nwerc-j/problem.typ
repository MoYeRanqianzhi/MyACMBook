#import "/book/theme/theme.typ": *

== 合力挖隧道 <prob:2020-nwerc-j>

#problem-info(source: [2020 ICPC 西北欧区域赛 J 题], level: [较难], limits: [公开赛 4 秒，1024 MB], tags: [深度优先搜索、图的分隔])

_Joint Excavation_，Timon Knigge。英文题面与中译均采用 CC BY-SA 3.0 许可。

#statement(lang: "en", label: "原文")[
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

给定一张连通无向图。从中取出一条非空的简单路径，再把剩下的结点平均分成两组，要求两组之间没有边相连。输出任意一种方案。

=== 思路

难点不在于把结点数分成两半，而在于分完后两组之间不能有边。与其先选路径再分组，不如找一个过程，让「两组之间没有边」始终成立，
然后在这个过程中找两组大小恰好相等的时刻。深度优先搜索（DFS，@sec:graph-search）就提供了这样的过程。

*DFS 的三种结点。* 在 DFS 进行的任意时刻，把结点分成三类：

- 还没访问过的结点，分给孩子甲；
- 已经访问完、退出了栈的结点，分给孩子乙；
- 正在栈里的结点，作为妈妈的路径。

DFS 每次从栈顶沿一条边走到一个未访问的结点，所以栈里的结点从栈底到栈顶依次相邻，构成一条不重复的路径，满足对示范路径的要求。

*甲、乙之间没有边。* 一个结点只有在它的所有邻居都已经访问过之后才会退栈。所以一个已退栈的结点，它的邻居都已访问过，
不可能是甲的结点。也就是说，乙的结点和甲的结点之间没有边。这对 DFS 树以外的边也成立。

*一定有一个时刻两组一样大。* 记 $D$ = 甲的结点数 $-$ 乙的结点数。设图有 $c$ 个结点，把根压入栈之后，甲有 $c - 1$ 个结点、乙有 0 个，$D = c - 1$。
之后每次「压入一个新结点」使甲少一个，每次「弹出一个结点」使乙多一个，两种动作都让 $D$ 恰好减 1。
DFS 结束时甲有 0 个、乙有 $c$ 个，$D = -c$。$D$ 每次减 1，从 $c - 1$ 降到 $-c$，中间一定经过 0。在 $D = 0$ 的时刻停下，
栈里的结点是路径，甲、乙各分到同样多的结点。

此时栈一定不空：图是连通的，根要等所有结点都访问完才会退栈，而那时甲已经是 0 个，$D$ 早就小于 0 了。所以路径非空。
$c = 1$ 时根刚压入栈，$D$ 就已经是 0，直接输出只含根的路径，两个孩子都分到 0 个洞室。

=== 实现要点

- $c$ 最多 $2 times 10^5$，一条链形的图会让递归深达 $2 times 10^5$ 层，可能爆栈，所以用一个数组 `path` 手工模拟 DFS 的栈。
- 每个结点用 `nextEdge[u]` 记下下次该检查的邻边下标。回到 `u` 时从这里继续，不必从头重新扫描邻边，每条边总共只检查常数次。
- 一次只沿一条边压入一个孩子，不能像 BFS 那样把所有未访问的邻居一起压入：那样栈里会同时有兄弟结点，栈就不再是一条路径。
- 跳过已访问的邻居不改变三类结点，不算一次动作。循环条件 `unseen != done` 就是 $D != 0$。
- 两个孩子分到的结点可能都是 0 个（路径经过了所有洞室），这时也要输出两个空行。

#code-file("/problems/intl/2020-nwerc-j/sol.cpp", title: "参考程序", note: [时间 $O(c + t)$])

=== 收获

- DFS 进行的任意时刻，栈里的路径都把「已经处理完的结点」和「还没访问的结点」隔开，两者之间没有边。需要用一条路径把图分成互不相连的两部分时，可以想到它。
- 证明「一定存在某个时刻满足条件」时，找一个每步恰好变化 1 的量：它从正数变到负数，中间一定经过 0（离散的介值定理）。
