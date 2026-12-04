#import "/book/theme/theme.typ": *

== 慢跑巡游 <prob:2023-nwerc-j>

#problem-info(source: [2023 ICPC 西北欧区域赛 J 题], level: [较难], limits: [8 秒，2 GiB], tags: [方向投影、状压 DP])

_Jogging Tour_，Paul Wild。英文题面与中译均采用 CC BY-SA 4.0 许可。题面版权 © 2023 NWERC 评审组。

#statement(lang: "en", label: "原文")[
You may know that in the 17th century, a group of Dutchmen founded a settlement called New Amsterdam on Manhattan Island that later went on to become New York City. Less well-known is the story of another group of Dutchmen that also moved over to America and founded a city called _New Delft_. Like its bigger counterpart, New Delft has been built on a grid made up of two sets of parallel streets that meet each other at a perpendicular angle.

Some stroopwafel bakeries have already been built in New Delft, but none of the streets have been constructed. Your task is to lay out the grid of streets. For this, you need to decide on an orientation for the grid so that there are two orthogonal directions for the two types of streets. Once the orientation is fixed, you may build arbitrary streets, as long as each of them has one of the two given directions, as shown in Figure J.1. Each street can be traversed in either direction.

#block(breakable: false)[
#align(center)[#image("sample.svg", height: 32mm)]
Figure J.1: Illustration of Sample Input 2 with a possible street layout that gives the shortest possible path that visits all bakeries in some order.
]

The street layout should be created in an optimal way for the annual _Stroopwafel Run_. This is an event in which a group of runners visits all the bakeries in some order of their choosing, and they may start and end their run at any point in the city. Your task is to come up with a grid layout that makes this shortest path as short as possible.

*Input*

The input consists of:

- One line with an integer $n$ ($2 <= n <= 12$), the number of stroopwafel bakeries in New Delft.
- $n$ lines, each with two integers $x$ and $y$ ($0 <= x,y <= 10^6$), the coordinates of one of the bakeries.

The bakeries are at distinct coordinates, so for any $1 <= i,j <= n$ with $i != j$, it holds that $(x_i, y_i) != (x_j, y_j)$.

*Output*

Output the length of the shortest possible path that visits all bakeries in some order, assuming an optimal grid layout.

Your answer should have an absolute or relative error of at most $10^(-6)$.
]

#statement(label: "译文")[
你也许知道，17 世纪有一群荷兰人在曼哈顿岛上建立了名叫新阿姆斯特丹的定居点，后来它发展成了纽约市。鲜为人知的是，另一群荷兰人也移居美洲，建立了一座名叫新代尔夫特的城市。和那座较大的姊妹城市一样，新代尔夫特的街道也按方格布局：两组街道各自平行，彼此垂直。

新代尔夫特已经有几家卖焦糖华夫饼的店，但还没有修建任何街道。你的任务是规划街道布局。先选定整个方格的朝向，也就定下了两类街道互相垂直的方向。选好后，只要每条街都沿其中一个方向，就可以任意修建，如图 J.1 所示。每条街都可以双向通行。

图 J.1 展示的是样例 2 的一种街道布局。在这种布局下，按适当顺序走遍所有店可以取得最短路程。

街道布局要尽可能有利于一年一度的焦糖华夫饼跑步活动。参加者要依次跑遍所有店，顺序自选，在城中任意地点起跑或停下都可以。请规划街道，让他们能够跑出的最短路线尽可能短。

*输入*　第一行是整数 $n$（$2 <= n <= 12$），表示新代尔夫特的华夫饼店数。接下来 $n$ 行，每行两个整数 $x,y$（$0 <= x,y <= 10^6$），给出一家店的坐标。任意两家店位置不同：对所有 $1 <= i,j <= n$ 且 $i != j$，都有 $(x_i,y_i) != (x_j,y_j)$。

*输出*　假设街道布局最优，输出按某种顺序走遍所有店的最短路线长度。答案的绝对误差或相对误差不得超过 $10^(-6)$。
]

#block(breakable: false)[
#ftable(columns: (auto, 1fr, 1fr), header: ([], [样例 1], [样例 2]),
  [输入], [`3` \
`0 1` \
`1 2` \
`3 0`], [`4` \
`1 4` \
`6 0` \
`5 3` \
`2 6`],
  [输出], [`4.24264068712`], [`11.1566387517`],
)
]

=== 题意简述
平面上有至多 12 家店。任选两个互相垂直的行走方向，再任选访问顺序，不必回到起点。求走遍所有店的最短路程。

=== 思路
先不转动方格。两家店之间沿街走，无论绕几次弯，两个街道方向上的位移都要分别走足。各走一段就能达到这个下界，也就是在这组坐标轴下的曼哈顿距离。街道可以任意加，所以把每段所需的街道都修出来，同一布局就能同时实现整条路线的这些距离。

*方向有无穷多个，为什么只试两店连线？*　先固定一个访问顺序。路线中一段位移的长度为 $L$、方向角为 $phi$。把街道转到角度 $theta$ 时，这一段的代价是
$ L (abs(cos(phi-theta)) + abs(sin(phi-theta))). $
角度变化时，只有在线段平行于某条街道时，绝对值里的正负号才可能改变。在相邻两个这样的角度之间，去掉绝对值后，每一项的二阶导数都是它自身的相反数。总路程为正，其二阶导数为负，因此这段区间上的最小值一定可以在端点取得。角度每转四分之一圈布局就重复，不必另外考虑首尾边界。把这个结论用于最优访问顺序，就知道至少有一个最优方向平行于它的某一段。事先不知道是哪段，只要枚举每一对店的连线就不会漏掉。

*对一个候选方向，怎样选顺序？*　取两家店的坐标差 $u$ 当方向向量。另一段位移 $v$ 在两条轴上的投影长度之和为
$ (abs(u dot.op v)+abs("cross"(u,v)))/norm(u). $
同一方向的分母不变，可以用分子作整数边权，算完整条路线后再除。坐标差不超过 $10^6$，点积和叉积的绝对值各不超过 $2 times 10^12$，至多 11 条边相加也能放进 `ll`。

用 @sec:dp-mask 的旅行商模板选访问顺序。原模板从 0 出发再回到 0，而这里可以任选起点和终点：另加一个虚拟的 0 号点，与任何店之间两个方向的边权都设为 0。任何巡回路线去掉这个点就是一条开路线，反过来，任何开路线也能用两条零权边补成巡回路线，两者最小代价相同。

=== 实现要点
`d[s][u]` 是从 0 出发，恰好访问集合 `s`、最后停在 `u` 的最短路程。初始只到过 0，代价为 0；每步选一个未访问的店 `v`，把边权加到当前值上，更新扩大后的集合。所有点都访问过后再接回虚拟点。每个方向花 $O(n^2 2^n)$ 时间，外层只有 $n(n-1)/2$ 个方向，状态表只留当前方向的一份。

点和投影沿用 @tpl:geo 的整数向量。不要在不同方向之间直接比较 DP 算出的分子：方向向量可能长短不同，每个方向都要先除以自己的长度。任意两家店坐标不同，分母不会为零。

#code-file("/problems/intl/2023-nwerc-j/sol.cpp", title: "参考程序", note: [时间 $O(n^4 2^n)$，空间 $O(n 2^n)$])

=== 收获
离散的访问顺序和连续的角度缠在一起时，可以先固定前者，找后者的最值只能出现在哪里。如果每条路线的临界角都来自同一个不大的候选集合，就可以反过来枚举候选角，让 DP 为它寻找最好的路线。
