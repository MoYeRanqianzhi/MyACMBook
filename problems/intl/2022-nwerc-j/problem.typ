#import "/book/theme/theme.typ": *

== 不在场证明 <prob:2022-nwerc-j>

#problem-info(source: [2022 ICPC 西北欧区域赛 J 题], level: [中等], limits: [3 秒，2 GiB], tags: [区间包含、最长链])

_Justice Served_，Michael Zündorf。英文题面与中译均采用 CC BY-SA 4.0 许可。题面版权 © 2022 NWERC 评审组。

#statement(lang: "en", label: "原文")[
#align(center + horizon)[#image("illustration.jpg", height: 16mm) #h(0.6em) _Rob. Pixabay License by Henning on Pixabay_]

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
配图：罗布。图片由 Henning 发布于 Pixabay，采用 Pixabay 许可。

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
每人有一个在场时间区间。一个区间可以为它完整包含的其他区间作证，要求按输入顺序，求出每个区间能向外追溯的最长作证链有几步。

=== 思路
把一个人的在场时间画成区间 $[l,r]=[a,a+t]$。能为他作证的人，就是区间完整包含他的人。可信度是从外向内套到当前区间时，最长能走过几层包含关系。两两检查包含关系需要 $O(n^2)$ 次比较，但 $n$ 可达 20 万。

先按左端点从小到大排序。若左端点相同，先处理右端点较大的区间，这样能作证的人一定已经算过。反过来，在处理过的人里，只要右端点不小于当前的 $r$ 就能作证。只需在这些人中查最高分，不用真的列出全部证人。

例如已有两名候选，甲离开得比乙晚，可信度也不低于乙。今后凡是乙能提供的证明，甲都能提供，而且分数不低。那么可以把乙从候选中删掉。删完这类候选后，将剩下的人按离开时间递增排列，可信度必然严格递减。因此第一个离开时间不小于 $r$ 的候选，恰好就是能给当前人作证的最高分证人。若找不到，当前人得 0 分。

=== 实现要点
用 `map` 以离开时间为键、可信度为值。先用 `lower_bound(r)` 查分，再写入当前人；若已有同一个右端点，新分数一定更高。向左逐个删除分数不高于新分数的候选，碰到第一个更高分就停：再往左的分数只会更高。右侧候选原来的分数都小于新分数，不用改。每个插入的元素至多被删一次，因此所有删除加在一起也只有 $O(n)$ 次。

例如 $[2,6]$ 和 $[3,6]$ 右端点相同，前者可以给后者作证；若把查找写成 `upper_bound` 就会漏掉。题目排除了两个完全相同的区间。排序时保留输入编号，否则最后打印出来的是处理顺序，不是要求的嫌疑人顺序。

#code-file("/problems/intl/2022-nwerc-j/sol.cpp", title: "参考程序", note: [时间 $O(n log n)$，空间 $O(n)$])

=== 收获
当转移要同时比较两个端点时，可以先用排序满足其中一个条件。对于另一个条件，只保留那些在适用范围和得分上不同时输给别人的候选；这里保留下来的分数恰好单调，查一次有序表就够了。
