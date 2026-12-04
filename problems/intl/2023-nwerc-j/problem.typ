#import "/book/theme/theme.typ": *

== 慢跑巡游 <prob:2023-nwerc-j>

#problem-info(source: [2023 ICPC 西北欧区域赛 J 题], level: [较难], limits: [8 秒，2 GiB], tags: [方向投影、状压 DP])

_Jogging Tour_，Paul Wild。© 2023 NWERC 评审组。原文及中译：CC BY-SA 4.0。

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

#block(sticky: true)[*Output*]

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

平面上有最多 12 家店。先任选一个角度 $theta$，把街道修成与 $theta$ 平行或垂直的方格；再任选访问顺序和起终点。
求走遍所有店的最短路程的最小值。

=== 思路

*方向固定时，两点间的距离。* 先把街道方向定下来。从一家店沿街走到另一家店，沿两个街道方向的位移都必须走够，
所以路程至少是两点在两个方向上的投影长度之和；街道可以随便修，沿两个方向各走一段就能达到这个值。
所以方向固定后，两店之间的距离就是这组坐标轴下的曼哈顿距离，整条路线的长度就是各段曼哈顿距离之和。

*最优方向一定平行于某两家店的连线。* 方向角 $theta$ 可以连续变化，不能全部枚举，下面说明只需试有限个候选。

先固定访问顺序。路线中一段长为 $L$、方向角为 $phi$ 的位移，在方向 $theta$ 下的长度是
$ L (abs(cos(phi - theta)) + abs(sin(phi - theta))). $
只有当这一段与某个街道方向平行时，绝对值里的某一项才会变号。在两个相邻的变号角度之间，去掉绝对值后，
每一段的长度都形如 $A cos theta + B sin theta$，它的二阶导数等于它自身的相反数。总路程是正数，所以总路程的二阶导数是负数，
即总路程在这一段角度区间上是凹函数，最小值一定在区间端点处取到。端点就是某一段与街道平行的角度。
方向每转 90 度街道布局就重复一次，所以不存在别的边界。

对最优的访问顺序应用这个结论，可知存在一个最优方向与最优路线中的某一段平行，也就是与某两家店的连线平行。
不知道是哪两家店，就枚举所有店对，一共 $n(n - 1) \/ 2 <= 66$ 个候选方向。

*候选方向下的距离用整数计算。* 取两家店的坐标差 $u$ 作为方向向量。另一段位移 $v$ 在 $u$ 方向和垂直方向上的投影长度分别是
$abs(u dot v) \/ norm(u)$ 和 $abs(u times v) \/ norm(u)$，曼哈顿距离为
$ (abs(u dot v) + abs(u times v)) / norm(u). $
同一个方向下，分母 $norm(u)$ 对所有边都一样，所以可以先用分子作为整数边权求最短路线，最后再除以 $norm(u)$。
坐标差不超过 $10^6$，点积和叉积的绝对值都不超过 $2 times 10^12$，最多 11 段相加也在 `long long` 范围内。

*方向固定后，求最短访问路线。* 这是不要求回到起点的旅行商问题，$n <= 12$，用状压 DP（@sec:dp-mask）。
状压 DP 的模板求的是从 0 号点出发、最后回到 0 号点的回路，这里起点和终点任选，可以加一个虚拟的 0 号点，
它到每家店、每家店到它的距离都是 0。一条从虚拟点出发、走遍所有店再回到虚拟点的回路，去掉两条零权边就是一条任意起终点的路线，反之亦然，
所以两者的最小值相同。

=== 实现要点

- `d[s][u]` 表示从虚拟点 0 出发，访问过的点集是 `s`、当前停在 `u` 时的最短路程（整数，还没除以 $norm(u)$）。
  初值 `d[1][0] = 0`，每一步走到一个没访问过的店，最后从每个终点回到 0。
- 每个候选方向做一次 DP，耗时 $O(n^2 2^n)$；66 个方向共约 $66 times 144 times 8192 approx 8 times 10^7$ 次转移，可以通过。
- 不同方向的分母 $norm(u)$ 不同，要先除以分母再比较各方向的结果。分母用 `sqrtl` 计算；两店位置不同，分母不会是 0。

#code-file("/problems/intl/2023-nwerc-j/sol.cpp", title: "参考程序", note: [时间 $O(n^4 2^n)$])

=== 收获

- 离散的选择（访问顺序）和连续的参数（角度）同时出现时，先固定离散的选择，分析连续参数的最优值只可能在哪些地方取到。
  如果这些候选点与离散选择无关、而且数量不多，就反过来枚举候选点，对每个候选点再求最优的离散选择。
- 一段区间上的凹函数，最小值在端点取到；分段的凹函数只需检查所有分段点。
