#import "/book/theme/theme.typ": *

== 圆形焦糖饼 <prob:2022-nwerc-c>

#problem-info(source: [2022 ICPC 西北欧区域赛 C 题], level: [中等], limits: [1 秒，2 GiB], tags: [二分答案、整点计数])

_Circular Caramel Cookie_，Maarten Sijm。© 2022 NWERC 评审组。原文及中译：CC BY-SA 4.0。

#statement(lang: "en", label: "原文")[
Stroopwafels – two crispy round waffles with a grid-like pattern on top, separated by a thin layer of gooey and delicious caramel – are simply the most amazing Dutch treat ever. Everybody loves them and your factory is known for making the best and the biggest stroopwafels in town… At least, until now.

This year, your archrival Rob had the audacity to open up another factory for stroopwafels and they have already announced that their stroopwafels will be even bigger than yours. Although the exact size of the new stroopwafels is a well-kept secret, your industrial spy managed to find out that the grid-like pattern of the stroopwafel consists of at most $s$ whole squares. You know for a fact that the area of each square is $1 thin "cm"^2$ and that the centre point of the stroopwafel always contains the common corner of the four adjacent squares in the centre (i.e., the squares are aligned to a Cartesian grid), as shown in Figure C.1.

#block(breakable: false)[
#align(center)[#image("sample.svg", height: 28mm)]
Figure C.1: Illustration of Sample Input 2, with the blue-enclosed region depicting the 60 whole squares that the cookie contains.
]

Needless to say, there is no way that you will let Rob outdo you and you plan on releasing a new edition of bigger stroopwafels. Since the production of bigger stroopwafels is more expensive, you naturally want to make them as small as possible. Thus, you are interested in the minimum radius of a stroopwafel with strictly more than $s$ squares.

*Input*

The input consists of:

- One line with an integer $s$ ($1 <= s <= 10^9$), the number of whole squares Rob's stroopwafel has at most.

*Output*

Output the minimum radius in centimetres of a stroopwafel with strictly more than $s$ whole squares. Your answer should have an absolute or relative error of at most $10^(-6)$.
]

#statement(label: "译文")[
焦糖华夫饼由两片酥脆的圆形华夫饼夹着薄薄一层香甜黏软的焦糖制成，表面压着方格纹，是荷兰最美味的点心。人人都爱吃，你的工厂也因做出全城最好吃、最大的焦糖华夫饼而闻名。至少到现在为止是这样。

今年，你的老对头罗布居然也开了一家华夫饼厂，还宣称他们的饼会比你的更大。新品的确切尺寸是个秘密，但你的商业间谍打听到，饼面上最多有 $s$ 个完整的方格。你知道每格的面积都是 1 平方厘米，饼的圆心总在中央四格共用的顶点上，也就是说，方格沿直角坐标网格排列，如图 C.1 所示。

图 C.1 是样例 2 的示意图（原图中是蓝线，本书印成深色粗线），粗线围住的区域就是饼中完整的 60 个方格。

你当然不肯被罗布比下去，打算推出更大的焦糖华夫饼。不过饼越大成本越高，因此你想让它在胜过对手的前提下尽量小。要让完整方格数严格大于 $s$，饼的半径最小是多少？

*输入*　一行，一个整数 $s$（$1 <= s <= 10^9$），表示罗布的饼最多有多少个完整方格。

*输出*　输出能够包含严格多于 $s$ 个完整方格的最小半径，单位是厘米。答案的绝对误差或相对误差不得超过 $10^(-6)$。
]

#ftable(columns: (auto, 1fr, 1fr), header: ([样例], [输入], [输出]),
  [1], [`11`], [`2.2360679775`],
  [2], [`59`], [`5.0000000000`],
)

=== 思路

*二分答案。* 半径越大，饼里的完整方格只会越多，所以「半径为 $r$ 时完整方格数是否大于 $s$」关于 $r$ 单调，可以二分（@tpl:bs）。

*只需二分整数。* 以圆心为原点，方格的顶点都是整点。一个方格完整地在圆内，当且仅当它离圆心最远的那个角在圆内或圆上。
所以完整方格数只在半径恰好经过某个整点 $(x, y)$ 时才会增加，这时 $r^2 = x^2 + y^2$ 是整数。
因此答案的平方一定是整数，可以二分整数 $d = r^2$，最后输出 $sqrt(d)$，完全避开浮点误差。

*给定 $d$，数完整方格。* 四个象限对称，只数第一象限再乘 4。第一象限里，以 $(x - 1, y - 1)$ 和 $(x, y)$ 为对角的方格，最远的角是 $(x, y)$，
它完整的条件是 $x^2 + y^2 <= d$。固定第 $x$ 列，满足条件的最大 $y$ 就是这一列的完整方格数。
$x$ 增大时这个最大 $y$ 只会变小或不变，所以不用每列重新开方：保留上一列的 $y$，不满足条件就一直减 1。
$x$ 从 1 往右、$y$ 从上往下，两者都只单调移动，一次计数是 $O(sqrt(d))$。

*二分的上界。* 取最小的正整数 $k$ 使 $4k^2 > s$。边长为 $2k$、中心在原点的正方形含 $4k^2$ 个方格，它的四个角离圆心的距离平方是 $2k^2$。
所以 $d = 2k^2$ 时圆能盖住这个正方形，完整方格数已经大于 $s$，答案在 $[0, 2k^2]$ 内。

=== 实现要点

- 注意两个不等号的方向：角恰好落在圆上时，这个方格算完整（`<=`）；方格数恰好等于 $s$ 时还不够，要严格大于 $s$。
  例如半径 5 时恰有 60 个完整方格，$s = 59$ 时答案是 5，$s = 60$ 时还要更大。
- 计数时 $y$ 的初值取 $2k$ 就够了：$d <= 2k^2 < (2k)^2$，第一列也不会漏数。
- $s <= 10^9$ 时 $k$ 约 $1.6 times 10^4$，$d$ 约 $5 times 10^8$，平方和用 `long long`。二分约 30 次，每次 $O(k)$。
- 输出用 `sqrtl`，保留 12 位小数，误差远小于 $10^(-6)$。

#code-file("/problems/intl/2022-nwerc-c/sol.cpp", title: "参考程序", note: [时间 $O(sqrt(s) log s)$])

=== 收获

- 答案是连续量时，先看它只在哪些值上会「跳变」。如果这些临界值能用整数精确表示（这里是半径的平方），就二分整数，不必做浮点二分。
- 统计圆内（或单调曲线下方）的整点时，相邻两列的边界单调，用一个指针跟着移动，避免每列重新求边界。
