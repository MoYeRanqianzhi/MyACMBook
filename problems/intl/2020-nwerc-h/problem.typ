#import "/book/theme/theme.typ": *

== 温泉 <prob:2020-nwerc-h>

#problem-info(source: [2020 ICPC 西北欧区域赛 H 题], level: [简单], limits: [2 秒，1024 MiB（公开赛）], tags: [逆向构造、排序])

_Hot Springs_，Timon Knigge。英文题面与中译均采用 CC BY-SA 3.0 许可。

#statement(lang: "en", label: "原文")[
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
冰岛因地热活动闻名，全国很大一部分电力和供暖都来自地热。地热还带来了一种享受：温泉。

卡勒正在游览冰岛一处著名的温泉。这里共有 $n$ 个池子，第 $i$ 个池子的温度是 $t_i$。长时间泡在暖和的池子里固然惬意，但卡勒的行程很紧，只打算在每个池子里泡一小会儿。泡温泉最舒服的地方在于冷热交替。为了尽兴，他想安排一个顺序，让相邻两池的温差不减。

#block(breakable: false)[
给定池温序列 $t_1,t_2,dots,t_n$，请把它重排成 $t'_1,t'_2,dots,t'_n$，使每个 $2 <= i <= n-1$ 都满足
$ abs(t'_(i-1)-t'_i) <= abs(t'_i-t'_(i+1)). $
]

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

从第一个池子开始往后排，很难保证后面还留有足够大的温差。不如倒过来，先定最后一步：所有温差里最大的是最高温减最低温，
就把最高温和最低温这两个池子放在最后两个位置。

*构造。* 把温度排序，然后从答案的最后一个位置往前填：交替取剩下温度中的最大值和最小值。
例如排序后是 $0, 1, 3, 4, 8$，从右往左依次放入 8、0、4、1、3，从左往右读就是 $3, 1, 4, 0, 8$，相邻温差依次是 2、3、4、8，不减。

*为什么正确。* 从后往前看，每放入一个新温度，它和后一个温度构成相邻的一对。设已经放好的最前面两个温度是 $p$ 和 $q$，
它们恰好是剩余温度（包括 $p$）的最小值和最大值，一个在区间左端，一个在区间右端。下一个放入的温度从另一端取，落在 $[min(p, q), max(p, q)]$ 之内，
所以它和 $p$ 的差不超过 $|p - q|$。从左往右读，就是温差不减。这个构造对任何输入都成立，所以永远不会输出 `impossible`。

=== 实现要点

排序后用两个下标指向剩余温度的两端，每取一个就移动相应的下标。相同的温度各算一个池子，不能去重。

#code-file("/problems/intl/2020-nwerc-h/sol.cpp", title: "参考程序", note: [时间 $O(n log n)$])

=== 收获

构造「相邻差不减」一类的序列时，从最大的那一步倒着往前排往往更容易：每一步只要保证新的差落在上一步的范围之内。
