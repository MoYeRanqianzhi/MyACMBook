#import "../theme/theme.typ": *

= 比赛模板

== 开赛清单 <sec:contest-start>

=== 一行编译运行 <sec:oneline>

把 `a.cpp`、`a.in` 和对照用的 `a.ans` 放在当前目录。每条命令输入一次，之后按上方向键调出重跑。
各终端的第一条命令比较输出，第二条只显示输出。命令在纸上折行时，仍在终端里输成一行。

Linux Bash：
```bash
g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a && ./a <a.in >a.out && diff -Zqs a.out a.ans
g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a && ./a <a.in >a.out && cat a.out
```

Windows cmd：
```bat
g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a.exe&& a.exe<a.in>a.out&& fc /w a.out a.ans
g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a.exe&& a.exe<a.in>a.out&& type a.out
```

Windows PowerShell 5.1 和 PowerShell 7 都用下面两条，由 cmd 处理输入重定向和 `&&`：
```powershell
cmd /c "g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a.exe&& a.exe<a.in>a.out&& fc /w a.out a.ans"
cmd /c "g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a.exe&& a.exe<a.in>a.out&& type a.out"
```

`&&` 只在前一步退出状态为 `0` 时继续；编译或运行失败都不会开始比较。程序运行时会覆盖 `a.out`。
Bash 下 #box[`diff -Zqs`] 忽略行尾空白，不区分 CRLF 和 LF，并报告两文件相同或不同。
Windows 下 `fc /w` 也不区分 CRLF 和 LF；它忽略行首、行尾的空白，并把行中的连续空格或制表符当成一个空格比较。
`fc` 会显示是否存在差异；空格本身有意义时，不要用 `/w`。

#block(breakable: false)[
+ 在比赛允许的位置建一个独立目录，进入该目录。把 @tpl:acm 抄成 `main.cpp`，先在 `solve()` 里读一个整数并原样输出。
+ 用当前机器的终端编译。确认没有报错或警告，再运行可执行文件。先直接输入一个数，再把同一个数放进 `in.txt`，用重定向重跑，两次都要看到预期输出。
+ 确认评测语言和题目的输入组数。每题另存源码；调试时保留样例和第一组出错的输入，不要拿下一组数据覆盖它。

Linux 的 Bash：
```bash
mkdir contest
cd contest
# 保存 main.cpp 和 in.txt 后执行：
g++ -std=c++20 -O2 -Wall main.cpp -o a
./a
./a < in.txt
```

Windows 的 cmd：
```bat
mkdir contest
cd contest
rem 保存 main.cpp 和 in.txt 后执行：
g++ -std=c++20 -O2 -Wall main.cpp -o a.exe
a.exe
a.exe < in.txt
```

在 PowerShell 中运行当前目录的程序要写 `.\a.exe`；文件重定向见 @sec:toolchain。
手输多组数据直到文件结束时，Linux 在空行按 Ctrl+D，Windows 控制台在空行按 Ctrl+Z 再按回车。
这会结束输入，不等同于 Ctrl+C 中断程序。按预定个数读取的程序则不必手动发结束符。
]

== 工具链与命令行 <sec:toolchain>

=== 编译选项

#ftable(columns: (1.8fr, 1.15fr, 1.65fr), header: ([选项], [作用], [何时使用]),
  [`-o a` 或 `-o a.exe`], [指定输出文件名], [每次明写，避免误跑旧文件。],
  [`-std=c++11` / `-std=c++14` / `-std=c++17` / `-std=c++20` / `-std=c++23`],
  [选择 C++ 标准模式], [本书用 C++20，按评测支持的版本选择。],
  [`-std=gnu++11` / `-std=gnu++14` / `-std=gnu++17` / `-std=gnu++20` / `-std=gnu++23`],
  [选择带 GNU 扩展的模式], [需要 GNU 扩展语法时用；标准年份不变。],
  [`-O2`], [开启常用优化], [交题前用它测时间。],
  [`-Wall`], [开启一批常见警告], [平时开启；名称不代表开启全部警告。],
  [`-Wextra`], [开启更多警告], [日常与 `-Wall` 同用。],
  [`-Wshadow`], [警告变量遮蔽], [怀疑局部变量盖住了外层同名变量时。],
  [`-g`], [保留调试符号], [本地定位崩溃；常和 `-O0` 一起用。],
  [`-DLOCAL`], [定义宏 `LOCAL`], [开启 `#ifdef LOCAL` 内的调试代码。],
  [`-D_GLIBCXX_DEBUG`], [启用 libstdc++ 的容器检查], [查越界和无效迭代器；同一个程序的各源文件用同一设置。],
  [`-fsanitize=address,undefined`], [插入内存与部分未定义行为检查], [Linux 上查越界、释放后访问或溢出；Windows 的 MinGW 不用这组检查。],
  [`-Wl,--stack=268435456`], [Windows 链接时指定栈保留大小], [本地深递归。Linux 用 #box[`ulimit -s unlimited`]，它是 shell 命令，不是编译选项。],
  [`-static`], [尝试静态链接], [有静态库且环境要求时用；产物常更大。],
  [`-fsyntax-only`], [只检查语法和类型，不生成程序], [快速查编译错误，不检查链接是否成功。],
)

#tip[深递归优先改迭代。本地加大栈：Linux 运行前用 `ulimit -s unlimited`；Windows MinGW 编译时加
  `-Wl,--stack=268435456`，预留 256 MiB。两者都不保证评测端的栈大小。]

`gnu++` 在同一版本的 C++ 标准上启用 GNU 扩展；评测的「GNU G++20」或「gnu++20」对本书而言与
`-std=c++20` 同属 C++20。省略 `-std` 时用编译器的默认模式：实测 MinGW g++ 14.1.0 默认是
`gnu++17`（`__cplusplus` 为 `201703L`），别假定别的版本相同。

#ftable(columns: (1fr, 1fr, 1fr), header: ([标准模式], [GNU 模式], [`__cplusplus`]),
  [`c++11`], [`gnu++11`], [`201103L`],
  [`c++14`], [`gnu++14`], [`201402L`],
  [`c++17`], [`gnu++17`], [`201703L`],
  [`c++20`], [`gnu++20`], [`202002L`],
  [`c++23`], [`gnu++23`], [`202302L`],
)
上表是 MinGW g++ 14.1.0 对两组模式的实测值；尚未完整实现新标准的编译器可能打印不同的值。

平时编译，Linux 与 Windows 分别用下面第一行、第二行。Windows 的命令在 cmd 和 PowerShell 中相同。
```sh
g++ -std=c++20 -O2 -Wall -Wextra main.cpp -o a
g++ -std=c++20 -O2 -Wall -Wextra main.cpp -o a.exe
```

排查崩溃时先用小输入复现。Linux 可用第一行；Windows 用第二行检查标准库容器，不代表能查出普通数组的越界。
```sh
g++ -std=c++20 -O0 -g -DLOCAL -fsanitize=address,undefined main.cpp -o a
g++ -std=c++20 -O0 -g -DLOCAL -D_GLIBCXX_DEBUG main.cpp -o a.exe
```

#block(breakable: false)[
=== 运行与重定向

`<` 指定标准输入，`>` 把标准输出写入文件（覆盖已有内容）；`cerr` 默认留在终端。先检查输入、输出文件名没有写反。

#ftable(columns: (1fr, 2.7fr), header: ([终端], [命令]),
  [Linux Bash], [`./a < a.in > a.out`],
  [Windows cmd], [`a.exe < a.in > a.out`],
  [Windows PowerShell], [`cmd /c "a.exe < a.in > a.out"`],
)
]

PowerShell 不支持用 `<` 重定向标准输入，借 cmd 可同时避免输出编码问题。Windows PowerShell 5.1
直接用 `>` 写原生程序的文本输出，文件通常是带 BOM 的 UTF-16LE；PowerShell 7.4 起，原生程序的标准输出用
`>` 重定向时保留字节。把输出传给另一个 PowerShell 命令则仍可能经过文本解码。

也可在 `main()` 开头、首次读入之前临时绑定 `a.in`；保留默认输入路径，提交时不要定义 `LOCAL`，也不要把
`freopen` 移到条件编译之外。
```cpp
#ifdef LOCAL
    if (!freopen("a.in", "r", stdin)) return 1;
#endif
```

=== 比较输出

Linux 下普通 `diff` 用 `<` 标出第一份文件的行、`>` 标出第二份的行；没有输出且状态为 `0` 才表示一致。
`-y` 并排显示，两边不同的行之间有分隔标记。`cmp` 逐字节比较，默认只报第一个不同的字节位置或提前结束的文件。
```bash
diff a.out a.ans
diff -b a.out a.ans
diff -w a.out a.ans
diff --strip-trailing-cr a.out a.ans
diff -y a.out a.ans
cmp a.out a.ans
```

`-b` 忽略空白数量的区别，`-w` 连有无空白也忽略，`--strip-trailing-cr` 可排除 CRLF 与 LF 的行尾差异。
排查时也检查最后一行有没有换行；不要把忽略空白后的相同当成逐字节相同。

cmd 的 `fc` 以文件名和成对的上下文显示差异。用 `/w` 忽略行首、行尾的空白，并把其余连续空白按一个空格比较；用 `/n` 显示行号；没有差异时
退出状态为 `0`。
```bat
fc a.out a.ans
fc /w a.out a.ans
fc /n a.out a.ans
```

PowerShell 中 `fc` 可能是别名，不是 cmd 的文件比较器。下例按读到的行比较，区分大小写，`<=` 来自 `a.out`，`=>` 来自
`a.ans`。它不保证发现所有换序，也不检查换行字节；顺序或字节是答案的一部分时改用逐字节比较。
```powershell
Compare-Object @(Get-Content a.out) @(Get-Content a.ans) -CaseSensitive
```

=== 退出状态与时间

程序运行后立即查看状态，不要先执行其他命令。`0` 通常表示正常退出，不能证明答案正确；非零先查程序自己的
错误分支，再查异常。
#ftable(columns: (1fr, 2.7fr), header: ([终端], [查看上一条原生程序的退出状态]),
  [Linux Bash], [`echo $?`],
  [Windows cmd], [`echo %errorlevel%`],
  [Windows PowerShell], [`$LASTEXITCODE`],
)

#ftable(columns: (1.05fr, 2fr, 1.7fr), header: ([环境], [常见状态], [先查什么]),
  [Windows], [`3221225477`（`0xC0000005`）], [访问违规：空指针、越界。],
  [Windows], [`3221225725`（`0xC00000FD`）], [栈溢出：深递归、巨大局部数组。],
  [Windows], [`3221225620`（`0xC0000094`）], [整数除零：除数来源、空集合。],
  [Linux Bash], [`139`（`SIGSEGV`）], [非法内存访问，也可能是栈溢出。],
  [Linux Bash], [`136`（`SIGFPE`）], [常见于整数除零等算术异常。],
  [Linux Bash], [`134`（`SIGABRT`）], [程序主动中止，例如断言失败。],
)
cmd 或 PowerShell 有时把 Windows 状态打印成负的有符号整数；按十六进制看是同一个 32 位状态。
Linux Bash 遇到信号终止时，退出状态通常是信号编号加 128；程序也可能主动返回相同整数。

```bash
time ./a < a.in
```
```powershell
Measure-Command { cmd /c "a.exe < a.in > a.out" }
```
Bash 看 `real`（经过时间），也可看 `user`、`sys`；PowerShell 看 `TotalMilliseconds`，其中包含启动 cmd 的时间。
测程序常数用同一份接近上界的输入，不要拿手输的等待时间和评测时间比较。

#block(breakable: false)[
== 主模板 <tpl:acm>

#code-file("/code/template/acm.cpp", prefix: "acm", title: "主程序")
]

#ftable(columns: (0.65fr, 4fr), header: ([行号], [作用]),
  [1], [包含 GNU C++ 的常用标准库头。],
  [2、3], [使用 `std` 内的名字，不必每次写 `std::`；第 3 行空行分隔头部。],
  [4、5、6], [分别简写有符号、无符号 `long long` 和两个 `int` 的数对。],
  [7], [`all(v)` 展开成一对迭代器，例如 `sort(all(v))`。参数会求值两次，传变量而不是有副作用的表达式。],
  [8、9], [`sz(v)` 把容器大小转成 `int`；只在放得下时用。第 9 行空行分隔常量。],
  [10、11], [常用的整型无穷大哨兵；不是类型上限。先按题意估计真值范围，再选哨兵。],
  [12、13], [默认模数；换模数时检查模板假设。第 13 行空行分隔函数。],
  [14–17], [在花括号内填单组逻辑，之后留空行。全局状态不随 `solve()` 自动清空。],
  [18], [程序从 `main()` 开始执行。],
  [19–21], [关闭与 C 流的同步，取消读入前对 `cout` 的自动刷新，空一行后处理组数。],
  [22、23], [默认一组；题首给出组数才去掉第 23 行的注释。],
  [24], [每组调用一次 `solve()`。],
  [25、26], [返回 `0` 表示正常结束，`}` 结束 `main()`。],
)

== 输入输出 <sec:contest-io>

=== 标准流

默认用 `cin`、`cout` 和主模板的两行设置。普通换行写 `cout << '\n';`，`endl` 还会刷新缓冲区。
交互题要在每次询问后显式 `cout << flush;` 再读回答。关闭同步后不要在同一标准流上混用 C 与 C++ 接口。

读取整数直到文件结束或提取失败时，让提取操作本身决定是否进入循环：
```cpp
int x;
while (cin >> x) {
    // 此时 x 刚刚读入成功。
}
```

#block(breakable: false)[
读完数字后若要读*下一行*，先丢弃当前行中的剩余字符和换行。若要的恰是本行剩余文本，不要调用 `ignore`。
```cpp
int n;
string line;
if (cin >> n) {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, line);
}
```
`getline` 取走换行但不把它放进 `line`，可读到空行。`getline(cin >> ws, line)` 会跳过所有前导空白，包括
空行和缩进，只在它们无意义时使用。
]

#block(breakable: false)[
=== 快读 <tpl:fio>

当大量整数或短词的输入确实占主要时间时，用固定缓冲区批量读取 `stdin`，减少逐字符的库调用。
#code-file("/code/template/fio.cpp", prefix: "fio", title: "缓冲输入", note: [线性扫描输入字节])
#usage[把模板放在 `solve()` 前。已知输入个数时用 `int n; fin >> n;`，或用
  `fin >> x >> s >> ch;` 连读。字符串按空白分词，`char` 读下一非空白字符；不读小数。
  整数须为十进制数字，可带负号但不支持正号。须保证每次都有合法输入。每次读入时间与跨过的字节数成正比，固定缓冲区 64 KiB，字符串另计。]
#warn[不要和 `cin`、`scanf` 混读 `stdin`。`fin` 不提供流状态，不能写 `while (fin >> x)`；未知组数时用
  标准流。输入按 ASCII 处理。负数的绝对值也必须装得进目标有符号类型，最小负值不适用；数与数用空白分隔。]
]

#block(breakable: false)[
=== 128 位整数 <tpl:i128>

两个 `long long` 的乘积可能装不进 `long long`，且不必用到任意精度时，可用支持 `__int128` 的 64 位 GNU C++ 编译器。
#code-file("/code/template/i128.cpp", prefix: "i128", title: "十进制读写", note: [每个数与位数成正比])
#usage[模板接在主模板的常量后。用 `__int128 x = read128();` 读十进制整数（可带负号，不带正号），用
  #box[`print128(x);`] 输出，再用 #box[`cout << '\n';`] 换行。乘法前转换，例如 `(__int128)a * b`；算完再转已来不及。]
#warn[模板先处理绝对值，输入和输出都不支持 $-2^127$；可用范围是 $[-(2^127-1), 2^127-1]$，
  每次调用 `read128()` 时都须有合法输入。输出函数不加分隔符；读写各需与十进制位数相称的时间和临时空间。]
]

=== `printf` / `scanf` 格式速查

输出传值，读入传变量地址（字符数组名本身就可传给 `%s`）。`scanf` 的返回值是成功赋值的项数。
#ftable(columns: (0.85fr, 1.48fr, 1.9fr), header: ([格式], [输出参数], [读入参数或注意点]),
  [`%d`], [`int`], [`int*`],
  [`%lld`], [`long long`], [`long long*`],
  [`%llu`], [`unsigned long long`], [`unsigned long long*`],
  [`%f`], [`double`（`float` 自动提升）], [`float*`；`double*` 用 `%lf`。],
  [`%.10f`], [`double`，保留十位小数], [只用于输出；输入格式没有小数位精度。],
  [`%Lf`], [`long double`], [`long double*`；MinGW 见下文。],
  [`%s`], [以零字符结尾的字符串], [`char buf[32]` 用 `%31s`，跳过前导空白后最多读 31 个非空白字符，为 `\0` 留一格。],
  [`%c`], [一个字符], [`char*`，含空白。格式写 `" %c"` 才会先跳过空白。],
  [`%x`], [`unsigned int`，十六进制], [`unsigned int*`，输入可带 `0x`。],
)

#warn[`long double` 不要交给 `%f`。旧 MinGW 的 C 运行库与编译器对 `long double` 的格式化支持可能不同，
  即使用 `%Lf` 也先测一组。比赛中需要保留 `long double` 时优先用 `cin`、`cout`；输出可用
  `cout << fixed << setprecision(10) << x;`。只有精度允许时才转成 `double`。]

#block(breakable: false)[
== 调试 <sec:contest-debug>

在文件头部放下面几行，编译时加 `-DLOCAL` 才打开。`#x` 把表达式的写法转成字符串；`(x)` 求值一次。
```cpp
#ifdef LOCAL
#define dbg(x) (cerr << #x << " = " << (x) << '\n')
#else
#define dbg(x) ((void)0)
#endif
```
]
`dbg(a[i])` 可打印值，前提是类型支持 `<<`。`cerr` 写标准错误，可用来打印当前组号、下标和中间答案，
但频繁打印会拖慢程序。不要写 `dbg(++i)`：提交版不执行表达式。

`assert(0 <= i && i < n);` 把应永远成立的条件写出来；失败时程序中止并指出源码位置。不要用它替代题意中的
输入分支。定义 `NDEBUG` 时断言被删去，不要把赋值、读入或自增放在断言里。

== 随机数、方向与循环 <sec:contest-small-templates>

#block(breakable: false)[
=== 随机整数与打乱 <tpl:rng>
#code-file("/code/template/rng.cpp", prefix: "rng", title: "随机数")
#usage[接在主模板常量后；`ll x = rnd(-5, 5);` 从闭区间均匀取值，要求左端不大于右端，端点为
  `long long`。`shuffle(all(v), rng);` 原地打乱，耗时与元素数成正比；取一个整数的期望时间为常数级。
  对拍想复现时，在第一次使用前调用 `rng.seed(123);`，同一环境用同样的调用顺序。]
]

=== 网格方向 <tpl:dir>
#code-file("/code/template/dir.cpp", prefix: "dir", title: "四邻与八邻")
#usage[接在主模板常量后。行号向下、列号向右。对 `k = 0, 1, 2, 3` 取 `(x + dx[k], y + dy[k])`
  依次得到上、右、下、左，八邻时循环到 `k < 8`。例如 0 起点网格先判 #box[`0 <= nx && nx < n`]、
  #box[`0 <= ny && ny < m`]，再访问格子。每格枚举固定四或八个方向，时间与空间都是常数级。]

=== 计数循环 <tpl:fori>
#code-file("/code/template/fori.cpp", prefix: "fori", title: "从 0 枚举")
#usage[写在 `solve()` 等函数内，已有非负的 `int n`，把操作填到空行。例如 `a` 有 `n` 个元素时用 `a[i]`。
  枚举半开区间 `[0, n)`；`n = 0` 时不进循环。循环本身耗时 $O(n)$，额外空间 $O(1)$。]

=== 范围循环 <tpl:fors>
#code-file("/code/template/fors.cpp", prefix: "fors", title: "按容器顺序遍历")
#usage[写在函数内，`a` 是遍历时返回元素引用的容器。`x` 引用当前元素，改 `x` 会改原容器中的元素（若该元素可写）。
  `vector<bool>` 要用 `auto&& x`。
  只读可写 `const auto& x`。循环不提供下标，每个元素访问一次，额外空间 $O(1)$。]
#warn[遍历 `vector` 时不要在循环里插入或删除元素，迭代器可能失效。]

== 对拍 <sec:stress>

选小规模输入，用一个容易验证的慢程序当参考。对同一份输入分别运行两个程序，找第一组输出不同的例子。
先比较答案，再手算反例判断谁错。全部一致只表示检查过这些数据。

#block(breakable: false)[
=== 数据生成器 <tpl:gen>
#code-file("/code/template/gen.cpp", prefix: "gen", title: "按种子生成数据")
]

#usage[单独保存为 `gen.cpp`。脚本把正整数种子作为第一个命令行参数；无参数时用 `1`。示例第一行输出 `n`（1 到 10），
  第二行输出 `n` 个整数（1 到 100）。`randPerm(n)` 返回 `1..n` 的排列，
  `randTree(n)` 对 `1 <= n < INT_MAX` 返回同编号的树边，`randStr(n, 'a', 'c')` 返回长度为 `n`、字符在 `a` 到 `c` 之间的字符串。
  三个助手均用 $O(n)$ 时间和空间；排列长度和字符串长度为非负 `int`，字符范围的左右端点不可颠倒。]
#tip[替换生成逻辑为题目格式。除了随机输入，也要定向生成最小规模、全相等、极端权值和特殊图形。]

=== 参考程序 <tpl:brute>
#code-file("/code/template/brute.cpp", prefix: "brute", title: "暴力程序骨架")
#usage[单独保存为 `brute.cpp`。示例先读 `n`，再读 `n` 个 `long long`，输出其和；要求所有中间和装得下。
  示例时间与空间都是 $O(n)$。换题时改成独立、易核对的算法；`sol.cpp` 里的待测程序必须读写同样的格式。]

=== 对拍脚本

把 `sol.cpp`、`brute.cpp`、`gen.cpp` 和脚本放进一个单独目录。在 cmd 输入 `stress.bat`；
Bash 输入 #box[`bash stress.sh`]。每轮的种子是轮号，共试 100 轮。脚本会覆盖其同名产物；出错先复制 `stress.in`，
不要马上重跑。`stress.out` 是待测输出，`stress.ans` 是参考输出。脚本比较完整输出，对某些允许多种答案的题，
需要自行把比较改为检查答案是否有效。

#block(breakable: false)[
#code-file("/code/template/stress.bat", title: "Windows cmd", lang: "bat")
]
#block(breakable: false)[
#code-file("/code/template/stress.sh", title: "Bash", lang: "bash")
]

正常匹配退出 `0`，发现差异退出 `1`，编译、运行或比较失败退出 `2`。单轮卡住时手动中断。

== 数据范围与复杂度 <sec:complexity-budget>

先用题目的总时间预算估算。每秒约 $10^8$ 到 $3 times 10^8$ 次简单操作只是粗略参考；取模、哈希、指针跳转、
随机访存和大量输入都可能更贵。多组数据按各组复杂度求和，再单独检查内存峰值。
#ftable(columns: (1fr, 1.3fr, 2.55fr), header: ([规模 $n$], [常见上限], [典型做法]),
  [约 10], [$O(n!)$], [排列搜索，先算 $10!$ 量级；每个排列还有额外开销。],
  [约 20], [$O(n 2^n)$], [子集枚举和状态压缩；不要同时开许多大状态数组。],
  [约 40], [$O(2^(n/2) log (2^(n/2)))$], [折半搜索，半边枚举后排序。],
  [约 400], [$O(n^3)$], [三重循环的区间转移、Floyd；注意数据类型与常数。],
  [约 $10^4$], [$O(n^2)$ 已靠近预算], [双层枚举或简单 DP；时间紧时考虑 $O(n log n)$。],
  [约 $10^5$ 到 $10^6$], [$O(n log n)$ 或 $O(n)$], [排序、树状数组、扫描；频繁查询要另算总次数。],
  [约 $10^7$ 以上], [$O(n)$ 且常数小], [单遍扫描、线性筛；先算读入量和数组字节数。],
)

#block(breakable: false)[
== 提交前检查清单 <sec:submit-check>

+ 确认语言、组数、下标和区间；多组数据要重置容器、标记和答案。
+ 跑样例和最小、上界用例，核对负值、空解、平局及输出顺序。
+ 检查中间运算的类型、负模与除零；关掉 `LOCAL`，重新编译要上传的源码。
#ftable(columns: (0.72fr, 3.8fr), header: ([结果], [优先排查]),
  [RE], [用能复现的最小输入跑调试版。检查空容器、下标与迭代器、除零、递归深度和大局部数组。],
  [WA], [对拍缩小输入；手算边界、重复元素、平局、负值和多组数据。检查输出的行数、精度与顺序。],
  [TLE], [用上界形状计时；估算循环总次数，查二分是否推进、队列是否重复入队、是否逐行刷新。],
  [MLE], [把元素个数乘 `sizeof` 后相加，计入边的双向存储、每层 DP、容器容量与递归栈。],
)
]

#block(breakable: false)[
== 模板前缀索引 <sec:prefix-index>

#let tpl-where(key, fallback) = context {
  let target = label("tpl:" + key)
  let hits = query(target)
  if hits.len() == 0 { fallback } else {
    let loc = hits.first().location()
    [#ref(target, supplement: none)（#counter(page).at(loc).first() 页）]
  }
}

#ftable(columns: (50pt, 1.18fr, 0.82fr, 10pt, 54pt, 1.18fr, 0.82fr),
  header: ([前缀], [用途], [位置], [], [前缀], [用途], [位置]),
  [`acm`], [比赛主程序], tpl-where("acm", [比赛模板]), [], [`scc`], [强连通分量], [图论进阶],
  [`fio`], [缓冲快读], tpl-where("fio", [比赛模板]), [], [`kuhn`], [二分图最大匹配], [图论进阶],
  [`i128`], [128 位整数读写], tpl-where("i128", [比赛模板]), [], [`dinic`], [最大流], [图论进阶],
  [`rng`], [随机整数与打乱], tpl-where("rng", [比赛模板]), [], [`mcmf`], [最小费用最大流], [图论进阶],
  [`dir`], [网格移动方向], tpl-where("dir", [比赛模板]), [], [`lis`], [最长严格上升子序列], [动态规划],
  [`fori`], [计数循环], tpl-where("fori", [比赛模板]), [], [`mint`], [取模整数], [数论],
  [`fors`], [范围循环], tpl-where("fors", [比赛模板]), [], [`qpow`], [快速幂与组合数], [数论],
  [`gen`], [对拍数据生成器], tpl-where("gen", [比赛模板]), [], [`exgcd`], [扩欧、逆元与同余方程组], [数论],
  [`brute`], [对拍参考程序], tpl-where("brute", [比赛模板]), [], [`pollard`], [素性判断与因数分解], [数论],
  [`chash`], [散列表自定义哈希], [STL 容器手册], [], [`sieve`], [线性筛与欧拉函数], [数论],
  [`pbds`], [带秩查询的有序集合], [算法与库函数手册], [], [`mat`], [矩阵快速幂], [组合数学、线性代数与博弈],
  [`bs`], [整数二分], [基础算法], [], [`ntt`], [取模多项式乘法], [多项式与变换],
  [`dsu`], [并查集], tpl-where("dsu", [基础数据结构]), [], [`kmp`], [前缀函数与字符串匹配], [字符串],
  [`bit`], [树状数组], tpl-where("bit", [基础数据结构]), [], [`zfunc`], [Z 函数], [字符串],
  [`seg`], [区间加与区间和], tpl-where("seg", [基础数据结构]), [], [`shash`], [子串哈希], [字符串],
  [`lseg`], [通用懒标记线段树], tpl-where("lseg", [基础数据结构]), [], [`manacher`], [回文半径], [字符串],
  [`st`], [静态区间最值], tpl-where("st", [基础数据结构]), [], [`trie`], [字典树], [字符串],
  [`dij`], [非负权最短路], [图论基础], [], [`acam`], [多模式字符串匹配], [字符串],
  [`topo`], [拓扑排序], [图论基础], [], [`sam`], [后缀自动机], [字符串],
  [`lca`], [倍增求最近公共祖先], [树上问题], [], [`geo`], [点、叉积、凸包与面积], [计算几何],
  [`hld`], [重链剖分], [树上问题], [], [], [], [],
)
]
