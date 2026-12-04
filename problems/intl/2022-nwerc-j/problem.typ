#import "/book/theme/theme.typ": *

== 不在场证明 <prob:2022-nwerc-j>

#problem-info(source: [2022 ICPC 西北欧区域赛 J 题], level: [中等], limits: [3 秒，2 GiB], tags: [区间包含、最长链])

_Justice Served_，Michael Zündorf。© 2022 NWERC 评审组。原文及中译：CC BY-SA 4.0。

#statement(lang: "en", label: "原文")[
You finally managed to produce the ultimate stroopwafel with just the right number of squares on it. After the hard work, you left the stroopwafel unattended for a few seconds to get yourself a hot drink. Full of anticipation for your delicious treat, you came back just to see that your stroopwafel was gone! Even though you were only away for a short time, someone used the opportunity to steal it.

You looked at the security recordings and saw a total of $n$ suspects that had been in the room where you left your stroopwafel, each entering and leaving the room exactly once. After seeing this, you already had a good idea who took it since your archrival Rob – who has some background in robberies – was among the suspects. But you wanted to give him the benefit of the doubt and decided to interrogate every suspect. Unsurprisingly, every suspect claimed their own innocence. However, some suspects also provided an alibi for other suspects. Specifically, a suspect $A$ provided an alibi for suspect $B$ if and only if $A$ was in the room for the entire duration
$B$ was in the room.

You feel like a suspect is more convincing if they have an alibi provided by a suspect who is convincing themselves. Formally, a suspect without an alibi has
_convincingness_ $0$. Otherwise, their convincingness is $1$ more than the convincingness of the most convincing suspect who provides them with an alibi. Your task is to compute the convincingness of each suspect.

*Input*

The input consists of:

- One line with a single integer $n$ ($1 <= n <= 2 dot.op 10^5$), the number of suspects.

- $n$ lines, each with two integers $a$ and $t$ ($1 <= a,t <= 10^9$), the time at which each suspect arrived and the duration they stayed.

It is guaranteed that no two suspects who arrived at the same moment stayed for the same duration.

*Output*

Output the convincingness of each suspect.
]

#statement(label: "译文")[
你终于做出了完美的焦糖华夫饼，连饼上的格子数都恰到好处。忙完后，你把饼放在一旁，去给自己倒一杯热饮。等你满心期待地回来，饼竟然不见了！你只离开了几秒钟，却有人趁机把它偷走了。

你查看监控，发现一共有 $n$ 名嫌疑人进过放饼的房间，每人都只进出过一次。你的老对头罗布以前与抢劫案有过牵连，而且就在其中，你已经大致猜到了是谁。不过你还是决定先不下结论，逐一询问。每个人都说自己无辜，倒也不出所料。但有些嫌疑人还为别人作了不在场证明。当且仅当 $B$ 在房间里的整段时间 $A$ 都在场，$A$ 才为 $B$ 作证。

在你看来，如果为某人作证的嫌疑人自己也可信，那么这个人就更可信。具体地说，没有人为其作证的人可信度为 0。否则，一个人的可信度等于所有为其作证者中最高的可信度加 1。你的任务是求出每个嫌疑人的可信度。

*输入*　第一行是整数 $n$（$1 <= n <= 2 times 10^5$），表示嫌疑人数。接下来 $n$ 行，每行两个整数 $a$ 和 $t$（$1 <= a,t <= 10^9$），分别表示一名嫌疑人的到达时间和停留时长。保证同时到达的两人停留时长不同。

*输出*　输出每名嫌疑人的可信度。
]

#block(breakable: false)[
#ftable(columns: (auto, 1fr, 1fr), header: ([], [样例 1], [样例 2]),
  [输入], [`4` \
`2 8` \
`1 7` \
`4 5` \
`5 2`], [`5` \
`2 4` \
`3 3` \
`2 2` \
`4 2` \
`4 1`],
  [输出], [`0 0 1 2`], [`0 1 1 2 3`],
)
]

=== 题意简述

每人在场的时间是一个区间。区间 $A$ 完整包含区间 $B$ 时，$A$ 为 $B$ 作证。按输入顺序，对每个区间求：从它往外，一层套一层的包含链最长有几层。

=== 思路

把每人在场的时间写成区间 $[l, r] = [a, a + t]$。能为他作证的人，就是区间完整包含 $[l, r]$ 的人；他的可信度等于这些人中最高的可信度加 1。
这是一个按包含关系递推的动态规划。直接两两比较是 $O(n^2)$，$n = 2 times 10^5$ 时太慢，要用排序和一个有序表来加速。

*按左端点排序，满足一半条件。* 把区间按左端点从小到大排序，左端点相同时右端点大的排前面。
这样，包含当前区间的区间一定排在它前面，处理当前区间时它们的可信度都已算出。
反过来，排在前面的区间左端点都不大于 $l$，只要右端点不小于 $r$，就包含当前区间。
所以问题变成：在已经处理过的区间中，右端点 $>= r$ 的那些人里，可信度最高是多少。

*删去没用的候选，剩下的可信度单调。* 设已处理的甲、乙两人，甲的右端点不小于乙，可信度也不低于乙。以后凡是乙能作证的区间，
甲也能作证（右端点更大），而且甲的可信度不低。所以乙再也不会成为最优的证人，可以删掉。

把这类候选都删掉后，剩下的人按右端点从小到大排列时，可信度一定严格递减（否则右边那个就会让左边的被删掉）。
于是右端点 $>= r$ 的候选中可信度最高的，就是右端点最小的那一个，也就是第一个右端点 $>= r$ 的候选，用 `lower_bound(r)` 一次就能找到。
找不到时没有人能作证，可信度为 0。

*加入当前区间并删除被它淘汰的候选。* 当前区间算出可信度 $v$ 后，以右端点 $r$ 为键放进有序表。它左边（右端点更小）的候选中，
可信度不超过 $v$ 的都被它淘汰，从紧挨着的那个开始往左删，遇到第一个可信度大于 $v$ 的就停，因为再往左的可信度更高。
它右边的候选可信度都比 $v$ 小吗？是的：右边第一个候选就是刚才查到的证人，可信度是 $v - 1$，更右边的更小。所以右边不用动。

=== 实现要点

- 用 `map<int, int>` 存「右端点 $->$ 可信度」。先查询，再用 `insert_or_assign` 写入：右端点相同的旧候选，可信度一定小于新值，直接覆盖。
- 查询必须用 `lower_bound(r)`（右端点 $>= r$），不能用 `upper_bound`。例如 $[2, 6]$ 包含 $[3, 6]$，右端点相等也算包含。
- 排序时要带上输入编号，答案按编号写回，最后按输入顺序输出。
- 每个区间最多插入一次、删除一次，总时间 $O(n log n)$。

#code-file("/problems/intl/2022-nwerc-j/sol.cpp", title: "参考程序", note: [时间 $O(n log n)$])

=== 收获

- 二维的包含或支配关系，先按一维排序，把一半条件变成「排在前面」，再用数据结构处理另一维。
- 「某一维更大、得分也更高」的候选会让另一个候选永远没用，删掉它们后剩下的候选在两个维度上反向单调，查最优只要一次二分。
  这种保留「不被支配的候选」的做法，和单调栈、单调队列是同一个思路。
