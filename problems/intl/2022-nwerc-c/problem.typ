#import "/book/theme/theme.typ": *

== 圆形焦糖饼 <prob:2022-nwerc-c>

#problem-info(source: [2022 ICPC 西北欧区域赛 C 题], level: [中等], limits: [1 秒，2 GiB], tags: [二分答案、整点计数])

_Circular Caramel Cookie_，Maarten Sijm。英文题面与中译均采用 CC BY-SA 4.0 许可。题面版权 © 2022 NWERC 评审组。

#statement(lang: "en", label: "原文")[
#align(center + horizon)[#image("illustration.jpg", height: 16mm) #h(0.6em) _A traditional circular caramel cookie (stroopwafel)._]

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
配图：传统的圆形焦糖夹心华夫饼。

焦糖华夫饼由两片酥脆的圆形华夫饼夹着薄薄一层香甜黏软的焦糖制成，表面压着方格纹，是荷兰最美味的点心。人人都爱吃，你的工厂也因做出全城最好吃、最大的焦糖华夫饼而闻名。至少到现在为止是这样。

今年，你的老对头罗布居然也开了一家华夫饼厂，还宣称他们的饼会比你的更大。新品的确切尺寸是个秘密，但你的商业间谍打听到，饼面上最多有 $s$ 个完整的方格。你知道每格的面积都是 1 平方厘米，饼的圆心总在中央四格共用的顶点上，也就是说，方格沿直角坐标网格排列，如图 C.1 所示。

图 C.1 展示的是样例 2，蓝线围住的区域是饼中完整的 60 个方格。

你当然不肯被罗布比下去，打算推出更大的焦糖华夫饼。不过饼越大成本越高，因此你想让它在胜过对手的前提下尽量小。要让完整方格数严格大于 $s$，饼的半径最小是多少？

*输入*　一行，一个整数 $s$（$1 <= s <= 10^9$），表示罗布的饼最多有多少个完整方格。

*输出*　输出能够包含严格多于 $s$ 个完整方格的最小半径，单位是厘米。答案的绝对误差或相对误差不得超过 $10^(-6)$。
]

#ftable(columns: (auto, 1fr, 1fr), header: ([样例], [输入], [输出]),
  [1], [`11`], [`2.2360679775`],
  [2], [`59`], [`5.0000000000`],
)

=== 思路
增大半径，已经完全落进圆内的格子仍然在圆内。要找第一个达标的半径，可以用 @tpl:bs 的二分。半径是实数，但判定不需要小数：一个格子恰好被整个圆盖住时，它距离圆心最远的角在圆周上，半径的平方是两个整数的平方和。只要二分整数 $d=r^2$，输出时才开方。

以圆心为原点。第一象限内，每格最远的角就是右上角 $(x,y)$，两个坐标都从 1 开始。角在圆内或圆周上，这一格就完整地在圆内。固定 $x$，若最大可行的纵坐标是 $y$，这一列便有 $y$ 格。向右移动一列时，最大可行的纵坐标不会增大，所以保留上一列的 $y$，不断减小它，直到 $x^2+y^2 <= d$ 或 $y=0$。四个象限的格子一一对称，第一象限数出的总数乘 4 就是答案所需的计数。

怎样定二分上界？取最小的正整数 $k$ 使 $4k^2>s$。半径平方为 $2k^2$ 的圆经过 $(k,k)$，包含以原点为中心、边长为 $2k$ 的整个正方形，自然也包含其中的 $4k^2$ 格。于是答案在闭区间 $[0,2k^2]$ 中。一次判定里 $x$ 向右、$y$ 向下各走 $O(k)$ 步，不用每列重新开方。

=== 实现要点
程序从 $y=2k$ 开始往下找，因为 $d <= 2k^2 < (2k)^2$；第一列也不会漏格。边界上有两种不同的不等号：角恰在圆周上算作完整方格，而总数恰好是 $s$ 还不够。比如半径为 5 时恰有 60 格，$s=59$ 时达标，$s=60$ 时就要继续增大半径。

#code-file("/problems/intl/2022-nwerc-c/sol.cpp", title: "参考程序", note: [时间 $O(sqrt(s) log(s+1))$，空间 $O(1)$])

=== 收获
连续变化的量不一定要用浮点数二分。先找出答案只会在哪些时刻改变，再看这些临界值能否用整数精确表示。若相邻各列的可行边界单调，算过的边界位置还可以留给下一列。
