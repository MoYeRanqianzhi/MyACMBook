#import "/book/theme/theme.typ": *

== 温泉 <prob:2020-nwerc-h>

#problem-info(source: [2020 ICPC 西北欧区域赛 H 题], level: [简单], limits: [公开赛 2 秒，1024 MB], tags: [逆向构造、排序])

_Hot Springs_，Timon Knigge。英文题面与中译均采用 CC BY-SA 3.0 许可。

#statement(lang: "en", label: "原文")[
#align(center + horizon)[#image("illustration.jpg", height: 16mm) #h(0.6em) _Blue Lagoon by Andy Wang, Unsplash_]

Iceland is famous for its geothermal activity, which supplies the country with much of its electricity and heating. It is also a source of pleasure, in the form of hot springs.

Kalle is visiting one of Iceland's famous hot springs. It contains $n$ pools of water, where the $i$th one has temperature $t_i$. Although staying in one of the warmer pools for a long time sure is relaxing, Kalle is on a very tight schedule and just wants a quick dip in each of the pools. As you may know, the nicest thing about hot baths is the contrast between hot and cold. Therefore, to get the most out of his stay, Kalle wants to find an ordering of the pools so that the difference in temperature between subsequent pools is increasing.

Given a sequence of pool temperatures $t_1, t_2, dots , t_n$, rearrange them into a new sequence
$t'_1, t'_2, dots , t'_n$ such that for all $2 <= i <= n-1$ it holds that
$ abs(t'_(i-1) - t'_i) <= abs(t'_i-t'_(i+1)). $

*Input*

The input consists of:

- One line with an integer $n$ ($2 <= n <= 10^5$), the number of pools.
- One line with $n$ integers $t_1, dots , t_n$ ($-10^5 <= t_i <= 10^5$ for each $i$), the temperatures in each of the $n$ pools.

*Output*

Output a rearrangement of the sequence satisfying the given requirement. If no solution exists, output “`impossible`”. If there are multiple valid solutions, you may output any one of them.
]

#statement(label: "译文")[
配图：《蓝湖》，Andy Wang 摄，Unsplash。

冰岛因地热活动闻名，全国很大一部分电力和供暖都来自地热。地热还带来了一种享受：温泉。

卡勒正在游览冰岛一处著名的温泉。这里共有 $n$ 个池子，第 $i$ 个池子的温度是 $t_i$。长时间泡在暖和的池子里固然惬意，但卡勒的行程很紧，只打算在每个池子里泡一小会儿。泡温泉最舒服的地方在于冷热交替。为了尽兴，他想安排一个顺序，让相邻两池的温差越来越大。

给定池温序列 $t_1,t_2,dots,t_n$，请把它重排成 $t'_1,t'_2,dots,t'_n$，使每个 $2 <= i <= n-1$ 都满足
$ abs(t'_(i-1)-t'_i) <= abs(t'_i-t'_(i+1)). $

*输入*　第一行是整数 $n$（$2 <= n <= 10^5$），表示池子数。第二行是 $n$ 个整数 $t_1,dots,t_n$（每个 $t_i$ 都满足 $-10^5 <= t_i <= 10^5$），表示各池的温度。

*输出*　输出一个满足条件的重排。若无解，输出 `impossible`。若有多解，输出任意一种即可。
]

#ftable(columns: (auto, 1fr, 1fr), header: ([样例], [输入], [输出]),
  [1], [`3` \
`1 3 4`], [`4 3 1`],
  [2], [`6` \
`0 0 1 -1 -6 3`], [`0 1 3 -1 -6 0`],
)

=== 思路
从第一个池子开始选，很难保证后面还留着足够大的温差。不妨先定最后一步：整个序列里最大的温差就是最高温减最低温，可以放心把这两个池子放在末尾。

将温度排序，从答案的最后一个位置向前，交替取还没用过的最高温和最低温。例如排好序的温度为 $0,1,3,4,8$，从右往左放入 $8,0,4,1,3$，从左往右读就是 $3,1,4,0,8$，温差依次为 $2,3,4,8$。

为什么每一步都成立？从后往前看，相邻两个已选温度是某个区间的两个端点。下一步保留刚选的端点，再从另一侧向内取一个温度。新区间包含在旧区间里，长度只会变小或保持不变。倒过来读，温差便不会减小；这个构造也说明不可能无解。

=== 实现要点
排序后让两个下标分别指向剩余温度的两端，每取一个就移动相应的下标。温度相同的两个池子仍各占一个位置，不能去重。最后只剩一个池子时，两端下标重合，照常取一次即可。

#code-file("/problems/intl/2020-nwerc-h/sol.cpp", title: "参考程序", note: [时间 $O(n log n)$，空间 $O(n)$])

=== 收获
要构造相邻差不减的排列时，可以从最大的那一步向前安排。如果相邻两步跨过的数值区间彼此包含，就不必逐项比较温差了。
