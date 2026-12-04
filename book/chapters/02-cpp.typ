#import "../theme/theme.typ": *

= C++ 语法速查

这一章写给会编程、但对 C++ 不够熟的人。前几节是入门：一个程序由哪些部分组成，变量、循环、函数、数组怎么写；
后面按主题整理比赛里最容易出错的语法细节；最后两节讲怎样读懂编译器报错，以及怎样把代码写得清楚好改。
容器和库函数的完整用法在第 3、4 章。

== 语言版本 <sec:cpp-versions>

从 C++11 起，C++ 标准每三年出一版。比赛环境支持哪一版，取决于评测机上的 g++ 版本和题目页面给出的编译选项。
本书的代码按 *C++20* 编写；下表列出各版本带来的、比赛里真正用得上的特性。

#ftable(
  columns: (auto, 1fr),
  header: ([标准], [比赛中常用的新特性]),
  [C++11],
  [`auto`、范围 `for`、lambda、`nullptr`、`unordered_map`、`tuple`、`array`、`emplace_back`、
    列表初始化 `vector<int> v{1, 2, 3}`、`to_string` 与 `stoi`、`<random>`、`<chrono>`],
  [C++14], [lambda 参数可写 `auto`、函数返回类型可写 `auto`、二进制字面量 `0b1011`、数字分隔符 `1'000'000`],
  [C++17],
  [结构化绑定 `auto [x, y] = p;`、`if (int t = f(); t > 0)`、`gcd` 与 `lcm`、类模板参数推导 `pair p(1, 2.0)`、
    `optional`、`string_view`、`clamp`],
  [C++20],
  [带初始化语句的范围 `for`、`map` 和 `set` 的 `contains`、`<bit>` 中的 `popcount` 等、`ranges::sort(v)`、
    默认比较 `operator<=>`、`starts_with` / `ends_with`、`numbers::pi`],
  [C++23], [`print`、`ranges::to` 等。各版本 g++ 支持程度不一，本书不使用],
)

*判断赛场支持哪一版。* 先看题目或比赛说明里的语言选项，「GNU G++20」「gnu++20」都表示 C++20。
自己在终端测试时，用 `g++ --version` 看编译器版本，再按 @sec:toolchain 中的表打印 `__cplusplus`。
较老的 g++ 不认识 `-std=c++20`，这时改写成 `-std=c++2a`；同理，C++23 在旧编译器里写作 `-std=c++2b`。

*评测机只支持旧标准时怎么改。* 下表列出本书常用写法在旧标准中的替换方法：

#ftable(
  columns: (1.15fr, 0.55fr, 1.3fr),
  header: ([本书写法], [需要], [旧标准下的替换]),
  [`for (int u = q[i]; int v : g[u])`], [C++20], [先写 `int u = q[i];`，再写 `for (int v : g[u])`],
  [`s.contains(x)`], [C++20], [`s.count(x)`，或 `s.find(x) != s.end()`],
  [`popcount(x)`（`x` 须为无符号）], [C++20], [`__builtin_popcountll(x)`；参数是 `unsigned` 时也可以用它],
  [`ranges::sort(v)`], [C++20], [`sort(v.begin(), v.end())`],
  [`auto operator<=>(const P&) const = default;`], [C++20], [手写 `operator<`，见 @sec:cpp-struct；还要用 `==` 等其他比较时，也要分别手写],
  [`auto [x, y] = p;`], [C++17], [`auto x = p.first; auto y = p.second;`，或用 `tie(x, y) = p;`],
  [`gcd(a, b)`、`lcm(a, b)`], [C++17], [`__gcd(a, b)`，两个参数要是同一类型的非负数。`lcm` 写成 `a / __gcd(a, b) * b`；`a`、`b` 中有 0 时结果为 0，要单独判断],
  [`if (int t = f(); t > 0)`], [C++17], [把 `int t = f();` 移到 `if` 前],
  [`pair p(1, 2);`], [C++17], [`pair<int, int> p(1, 2);`，写出模板参数],
  [`[&](auto x) { ... }`], [C++14], [把 `auto` 换成具体类型],
  [`1'000'000`、`0b1011`], [C++14], [`1000000`、`11`],
)

#tip[C++11 之前的标准（C++98）没有 `auto` 类型推导，也没有 lambda。现在几乎所有比赛都至少支持 C++11；
  如果真遇到 C++98，模板里的 `using ll = long long;` 要改成 `typedef long long ll;`。`long long` 在 C++98 中只是 g++ 的扩展，照常能用。]

== 一个完整的程序 <sec:cpp-basics>

先看一个能直接提交的完整程序：读入正整数 $n$ 和 $n$ 个整数，输出它们的和与最大值。这里假设输入的数以及它们的和都在 `long long` 的范围内。

#code-file("/code/cpp/basics.cpp", title: "basics.cpp")

逐段说明：

- 第 1 行一次包含了比赛里常用的所有标准库头文件，不必再逐个写 `<iostream>`、`<vector>`。这是 g++ 自带的标准库特有的写法，比赛里通用。
- 第 2 行让标准库的名字可以直接写，例如 `cin` 而不必写成 `std::cin`。代价是可能与自己起的名字冲突，见 @sec:cpp-names。
- 第 4 行给 `long long` 起了短名字 `ll`。`long long` 能存约 $9 times 10^18$ 以内的整数，和、积可能超过
  $2 times 10^9$ 时都要用它。
- `main` 是程序入口，返回 `0` 表示正常结束。
- 第 7、8 行是加速输入输出的固定写法：关闭 C 与 C++ 输入输出的同步，并解除 `cin` 与 `cout` 的绑定，
  读写大量数据时能快好几倍。写了这两行就不要再混用 `scanf` 和 `cin`。
- `vector<ll> a(n)` 是长度为 $n$ 的数组，下标从 $0$ 到 $n - 1$。
- `for (ll x : a)` 依次取出 `a` 中的每个元素；`max(mx, x)` 取两者中较大的一个。
- `'\n'` 是换行。不要用 `endl`，它每次都会刷新输出缓冲，输出多时很慢。

#warn[`max`、`min` 的两个参数类型必须相同。`max(x, 0)` 在 `x` 是 `long long` 时编译失败，要写成 `max(x, 0LL)`
  或 `max<ll>(x, 0)`。]

=== 基本语句

```cpp
int a = 5, b = 2;
double c = 1.5;
bool ok = true;
char ch = 'A';            // 单个字符用单引号
string s = "hello";       // 字符串用双引号

if (a > b) {
    cout << "a\n";
} else if (a == b) {      // 判断相等用两个等号
    cout << "equal\n";
} else {
    cout << "b\n";
}

for (int i = 0; i < 10; i++) {   // 本来取 0 到 9，到 8 时提前退出
    if (i == 3) continue;        // 跳过本轮剩余部分
    if (i == 8) break;           // 结束整个循环
}

while (a > 0) a--;               // 只有一条语句时可以省略大括号
```

=== 函数

```cpp
// 返回类型 函数名(参数列表)。要求 e 非负，结果不超出 ll
ll power(ll base, int e) {
    ll r = 1;
    while (e--) r *= base;
    return r;
}

// void 表示没有返回值；int& 表示引用，函数里修改 x 会改到调用者的变量
void addOne(int& x) { x++; }
```

参数默认*按值传递*：函数拿到的是一份拷贝，改了也不影响外面。要修改外面的变量，或者参数是很大的 `vector`、
`string` 而不想拷贝，就用引用 `&`；只读不改时写 `const vector<int>& v`。

=== 数组与 `vector`

```cpp
const int N = 200005;     // 比数据上限多开一点
static int cnt[N];        // 静态数组：自动清零，不占用函数的栈空间
vector<int> v(n, 0);      // n 个 0
vector<vector<int>> g(n); // n 个空的 vector，常用来存图
vector<vector<ll>> dp(n + 1, vector<ll>(m + 1, 0)); // (n+1) 行 (m+1) 列的二维数组
v.push_back(7);           // 末尾加一个元素
int len = v.size();       // 元素个数
```

#warn[在函数里定义的普通数组不会自动清零，而且放在栈上，开到几十万个元素就可能让程序崩溃。大数组开成全局的，
  或者用 `vector`。]

=== 结构体

```cpp
struct Edge {
    int u, v;
    ll w;
};
Edge e{1, 2, 10};         // 按成员顺序初始化
vector<Edge> es;
es.push_back({3, 4, 5});
cout << e.u << ' ' << e.w << '\n';
```

== 整数与溢出 <sec:cpp-int>

#ftable(
  columns: (auto, auto, 1fr, auto),
  header: ([类型], [字节], [范围], [`printf`]),
  [`int`], [4], [$-2^31 tilde 2^31 - 1$，约 $plus.minus 2.1 times 10^9$], [`%d`],
  [`unsigned int`], [4], [$0 tilde 2^32 - 1$，约 $4.3 times 10^9$], [`%u`],
  [`long long`], [8], [$-2^63 tilde 2^63 - 1$，约 $plus.minus 9.2 times 10^18$], [`%lld`],
  [`unsigned long long`], [8], [$0 tilde 2^64 - 1$，约 $1.8 times 10^19$], [`%llu`],
  [`__int128`], [16], [约 $plus.minus 1.7 times 10^38$], [不能直接读写，见 @tpl:i128],
  [`char`], [1], [$-128 tilde 127$（g++ 在常见平台上）], [`%c`],
  [`bool`], [1], [`true` / `false`], [],
  [`double`], [8], [约 15 位有效数字], [`%lf` 读，`%f` 写],
  [`long double`], [16 或 12], [约 18 位有效数字], [`%Lf`，MinGW 下见 @sec:contest-io],
)

*溢出最常见的几种形式：*

```cpp
int a = 100000, b = 100000;
ll bad = a * b;            // 错：先按 int 相乘就已溢出，再转 long long 也救不回来
ll ok = (ll)a * b;         // 对：先把一个乘数转成 long long
ll ok2 = 1LL * a * b;      // 同上，另一种常见写法
ll big = 1 << 40;          // 错：1 是 int，左移 40 位是未定义行为
ll big2 = 1LL << 40;       // 对
ll x = 1e18;               // 可以：1e18 是 double，恰好能精确表示后转成整数
ll y = 1e18 + 1;           // 错：double 的精度不够，结果不是 1e18 + 1
```

- 不带后缀的整数常数，能放进 `int` 就是 `int`，放不下才依次变成 `long`、`long long`。所以 `1 << 40`、`100000 * 100000` 都按 `int` 计算而溢出，
  要写成 `1LL << 40`、`100000LL * 100000`。后缀 `LL` 表示 `long long`，`ULL` 表示 `unsigned long long`。
- `1e9` 这种写法是 `double`，赋给整数时会转换；绝对值不超过 $2^53$（约 $9 times 10^15$）的整数都能用 `double` 精确表示。
- 有符号整数溢出是*未定义行为*：结果不可预测，编译器优化后甚至可能把判断溢出的语句直接删掉。

#warn[`v.size()` 的类型是无符号的。`v` 为空时 `v.size() - 1` 不是 $-1$，而是 `size_t` 的最大值（64 位环境下约 $1.8 times 10^19$），
  `for (int i = 0; i < v.size() - 1; i++)` 会越界。写成 `i + 1 < v.size()` 或 `i < (int)v.size() - 1`。]

*无穷大的取法。* 常用 `INF = 0x3f3f3f3f`（约 $1.06 times 10^9$）：两个相加不会溢出 `int`，
而且 `memset(d, 0x3f, sizeof d)` 能把 `int` 数组的每个元素都设成它。`long long` 用
`LINF = 0x3f3f3f3f3f3f3f3fLL`（约 $4.6 times 10^18$）。

== 运算符的陷阱 <sec:cpp-operators>

#ftable(
  columns: (auto, 1fr, auto),
  header: ([写法], [实际含义], [正确写法]),
  [`a & b == c`], [`==` 优先级更高，等于 `a & (b == c)`], [`(a & b) == c`],
  [`1 << n - 1`], [`-` 优先级更高，等于 `1 << (n - 1)`], [按意图加括号],
  [`x ^ 2`], [按位异或，不是平方], [`x * x`],
  [`-7 / 2`], [结果是 `-3`，整数除法向 0 取整], [向下取整见下文],
  [`-7 % 3`], [结果是 `-1`，余数与被除数同号], [`r = x % m; if (r < 0) r += m;`],
  [`a = a++ + ++a`], [两处修改 `a` 的先后顺序没有规定，结果未定义], [拆成多条语句],
  [`if (a = 0)`], [把 0 赋给 `a`，条件永远为假], [`if (a == 0)`],
  [`x / 2 * 2.0`], [先做整数除法再乘，结果已丢失小数], [`x / 2.0 * 2`],
)

向下取整和向上取整的除法（`b > 0`）：

```cpp
ll floorDiv(ll a, ll b) { return a / b - ((a % b != 0) && (a < 0)); }
ll ceilDiv(ll a, ll b) { return a / b + ((a % b != 0) && (a > 0)); }
```

`&`、`^`、`|` 的优先级比 `==`、`<` 等比较运算还低（移位 `<<`、`>>` 则比比较运算高），例如 `x & 1 == 0` 实际是 `x & (1 == 0)`。
只要表达式里同时有 `&`、`|`、`^` 和其他运算符，就把位运算部分括起来。

== 浮点数 <sec:cpp-float>

- 用 `double`，不要用 `float`（只有约 7 位有效数字）。需要更高精度时用 `long double`。
- 计算出的浮点数带有舍入误差，不能直接用 `==` 比较，要允许一点误差：`fabs(a - b) < eps`，`eps` 通常取 $10^(-9)$ 到 $10^(-6)$，
  按数据的量级选。判断 $a$ 是否小于 $b$ 写成 `a < b - eps`；但这种带 `eps` 的比较不能用作 `sort` 的比较函数。
- 圆周率用 `acos(-1.0)`，或 C++20 的 `numbers::pi`。

输出固定位数的小数：

```cpp
cout << fixed << setprecision(10) << ans << '\n';  // 之后所有浮点数都按 10 位小数输出
printf("%.10f\n", ans);
```

*浮点结果转整数。* `sqrt`、`pow`、`log` 返回浮点数，结果可能差一点点，直接截断会出错：

```cpp
ll n = 999999999999999999LL;
ll r = sqrtl(n);                     // 可能比真正的结果大 1 或小 1
while (r * r > n) r--;               // 修正到 r * r <= n
while ((r + 1) * (r + 1) <= n) r++;
ll p = llround(pow(3, 20));          // 四舍五入后再转整数，不要直接截断
```

#warn[`pow` 只用于浮点计算。整数幂用循环或快速幂，`(int)pow(10, 2)` 在某些环境下会得到 `99`。]

`round`、`floor`、`ceil` 返回的仍是浮点数；要得到整数用 `llround(x)`，或 `(ll)floor(x)`。
保留 6 位小数输出时，如果结果是很小的负数，会输出 `-0.000000`；可以在 `fabs(x) < 0.5e-6` 时先把 `x` 设为 0 再输出。

== 字符与字符串 <sec:cpp-string>

字符本质上是整数，可以直接做加减：

```cpp
char c = 'd';
int k = c - 'a';          // 3：小写字母转成 0..25 的编号
char d = '0' + 7;         // '7'：数字转成字符
int v = '7' - '0';        // 7：数字字符转成数字
bool isLower = c >= 'a' && c <= 'z';
char up = c - 'a' + 'A';  // 'D'
```

`string` 是 C++ 的字符串，下标从 0 开始，长度用 `s.size()`：

```cpp
string s;
cin >> s;                       // 读一个单词：遇到空格或换行就停
s += 'x';                       // 末尾加一个字符，均摊 O(1)
s += "yz";                      // 末尾加一个字符串
string t = s.substr(1, 3);      // 从下标 1 开始取 3 个字符
if (s == t || s < t) {}         // 可以直接比较，按字典序
for (char& ch : s) ch = char(toupper((unsigned char)ch));
```

#warn[`s = s + c` 每次都会复制整个字符串，在循环里写会变成 $O(n^2)$。在末尾追加用 `s += c` 或 `s.push_back(c)`。]

*C 风格字符串*（`char s[N]`）在老代码和 `scanf` 里常见。它以 `'\0'` 结尾，长度要用 `strlen(s)` 求，
每次调用都要从头数一遍：

```cpp
char s[100005];
scanf("%100003s", s + 1);      // 从下标 1 开始存；最多读 100003 个字符，防止越界
int n = strlen(s + 1);          // 先存下长度，不要写进循环条件里
```

`string` 的常用成员函数见 @sec:stl-string，数值与字符串的转换（`stoi`、`to_string` 等）见第 4 章。

== 各种读入方式 <sec:cpp-input>

```cpp
// 1. 组数未知，读到文件结束
int x;
while (cin >> x) { /* 处理 x */ }
while (scanf("%d", &x) == 1) { /* 处理 x */ }

// 2. 以 0 0 结束的多组数据
int n, m;
while (cin >> n >> m && (n || m)) { /* 处理一组 */ }

// 3. 读一整行（可以含空格）
string line;
getline(cin, line);

// 4. 先读数字，再读下一整行：先丢掉数字所在行剩下的内容
cin >> n;
cin.ignore(numeric_limits<streamsize>::max(), '\n');
getline(cin, line);

// 5. 把一行拆成若干个数，个数不定
getline(cin, line);
stringstream ss(line);
vector<int> nums;
for (int y; ss >> y;) nums.push_back(y);

// 6. 字符网格
vector<string> grid(n);
for (auto& row : grid) cin >> row;   // grid[i][j] 是第 i 行第 j 列
```

#warn[`cin >> n` 之后直接 `getline`，读到的是数字所在行剩下的部分，通常是空串。上面的 `ignore` 丢掉这一行剩下的内容；
  也可以写 `cin >> ws`，但它会连空行和下一行开头的空格一起跳过。]

输出的几种常见写法：

```cpp
// 空格分隔，最后一个数后面换行
for (int i = 0; i < n; i++) cout << a[i] << " \n"[i == n - 1];
cout << (ok ? "YES" : "NO") << '\n';
cout << x << endl;              // 交互题：每次输出后必须刷新，endl 会刷新
cout << x << '\n' << flush;     // 与上一行等价
```

== 内存与数组大小 <sec:cpp-memory>

估算内存：`int` 4 字节，`long long` 8 字节。

#ftable(
  columns: (1fr, auto),
  header: ([声明], [内存]),
  [`int a[1000000]`（$10^6$）], [约 4 MB],
  [`long long a[10000000]`（$10^7$）], [约 80 MB],
  [`int a[5000][5000]`], [约 100 MB],
  [`vector<int>` 中每个元素], [4 字节，另有少量固定开销],
  [`vector<vector<int>>` 中每个内层 `vector`], [额外约 24 字节],
  [`map<int, int>` / `set<int>` 每个元素], [约 40 字节（64 位 g++）],
)

- *全局数组*在程序启动时自动清零，不占栈空间，大小只受题目内存限制。
- *局部变量*放在栈上。栈的大小因环境而异，例如 Windows 上用 MinGW 编译出的程序默认只有 2 MiB；很深的递归也消耗栈空间。
  在自己电脑上加大栈的方法见 @sec:contest-start。
- *多组数据*时，每组开始前要把用到的部分清空。不要每组都 `memset` 整个大数组：组数多时会超时。
  只清前 $n$ 个，或者用 `vector` 的 `assign(n, 0)`。

```cpp
memset(a, 0, sizeof a);         // 清零整个数组
memset(a, -1, sizeof a);        // 每个 int 设为 -1
memset(a, 0x3f, sizeof a);      // 每个 int 设为 0x3f3f3f3f
fill(a, a + n, 5);              // 前 n 个设为 5，任意值都可以
v.assign(n, 0);                 // vector 重置为 n 个 0
```

#warn[`memset` 按字节填充：把参数截成一个字节，再写到每个字节上，所以只能填 `0`、`-1`、`0x3f` 这类每个字节都相同的值。`memset(a, 1, sizeof a)`
  得到的是 `0x01010101`，不是 1。]

== 引用、递归与 lambda <sec:cpp-functions>

*引用*是变量的别名。范围 `for` 里要修改元素，或者元素很大不想拷贝时，就用引用：

```cpp
for (auto& x : v) x *= 2;                  // 修改 v 里的元素
for (const auto& s : words) cout << s;     // 只读，避免拷贝字符串
auto& row = grid[i];                       // row 就是 grid[i] 本身，改 row 即改 grid[i]
```

*lambda* 是在函数里就地定义的、没有名字的函数，常用来写比较规则或者短小的辅助函数：

```cpp
// [&] 表示按引用使用外面的变量
auto inside = [&](int x, int y) { return x >= 0 && x < n && y >= 0 && y < m; };
sort(v.begin(), v.end(), [](int a, int b) { return a > b; });  // 从大到小排序
```

要让 lambda 递归调用自身，比赛里有两种写法：

```cpp
// 写法一（C++14 起）：把自己作为参数传进去，速度和普通函数一样
auto dfs = [&](auto&& self, int u, int fa) -> void {
    for (int v : g[u])
        if (v != fa) self(self, v, u);
};
dfs(dfs, 0, -1);

// 写法二（C++11 起）：std::function，写法直观，但每次调用有额外开销，深递归时会慢一些
function<void(int, int)> dfs2 = [&](int u, int fa) {
    for (int v : g[u])
        if (v != fa) dfs2(v, u);
};
dfs2(0, -1);
```

#tip[写法一要写明返回类型（上面的 `-> void`）：函数体里先调用了自己，编译器这时还推导不出返回类型，会报错。
  递归层数可能达到 $10^5$ 以上时（例如一条链的树），考虑改成用栈或 BFS 序的迭代写法。]

== 结构体与比较 <sec:cpp-struct>

`sort`、`set`、`map`、`priority_queue` 都需要知道元素怎么比大小。给结构体定义 `operator<` 即可：

```cpp
struct Node {
    int d, id;
    // 先按 d 从小到大，d 相同时按 id 从小到大
    bool operator<(const Node& o) const {
        if (d != o.d) return d < o.d;
        return id < o.id;
    }
};
vector<Node> v;
sort(v.begin(), v.end());       // 用上面定义的 <
set<Node> s;                    // set 也用它判断大小和相等
```

C++20 可以让编译器按成员顺序自动生成全部比较运算：

```cpp
struct P {
    int x, y;
    auto operator<=>(const P&) const = default;  // 先比 x，再比 y；同时得到 ==
};
```

#pagebreak(weak: true)
*比较函数必须是「严格小于」。* 对相等的元素必须返回 `false`。写成 `<=` 时，`sort` 可能越界崩溃，`set` 也可能存进重复元素。
此外，小于关系要能传递；「两者互相都不小于对方」视为相等，这个相等关系也要能传递。

```cpp
sort(v.begin(), v.end(), [](const Node& a, const Node& b) {
    return a.d <= b.d;          // 错：相等时返回了 true
});
```

`priority_queue` 默认是*大根堆*，堆顶是最大的元素。要小根堆：

```cpp
priority_queue<int, vector<int>, greater<int>> pq;   // 堆顶是最小值
priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> q; // Dijkstra 常用
```

自定义结构体放进小根堆时，最简单的办法是在 `operator<` 里把比较方向反过来，并加注释说明。

== 现代 C++ 的常用写法 <sec:cpp-modern>

```cpp
auto it = mp.find(key);                     // auto：类型由编译器推导，省去很长的类型名
for (auto [k, v] : mp) {}                   // 结构化绑定：直接拆开 pair（C++17）
for (auto& [k, v] : mp) v++;                // 加 & 可以修改 value
auto [q, r] = pair(a / b, a % b);           // 拆开任意 pair 或 tuple
// if 带初始化语句，it 只在 if 内可见（C++17）
if (auto it = mp.find(key); it != mp.end()) {}
if (st.contains(x)) {}                      // set / map 是否含有 x（C++20）
v.emplace_back(1, 2);                       // 在末尾直接构造，同 push_back({1, 2})
tuple<int, int, int> t{1, 2, 3};
auto [a1, b1, c1] = t;
int bits = popcount(12u);                   // 二进制中 1 的个数，参数须无符号（C++20）
ranges::sort(v);                            // 等价于 sort(v.begin(), v.end())（C++20）
```

== 宏、常量与命名冲突 <sec:cpp-names>

*常量*用 `const` 或 `constexpr`，不要用 `#define`。宏只是文本替换，不受类型和括号的保护：

```cpp
#define SQ(x) x * x       // SQ(a + 1) 展开成 a + 1 * a + 1
const int N = 200005;     // 推荐
```

*`#define int long long`* 是一种常见的偷懒写法，想把所有 `int` 都换成 `long long`。本书不用它：标准不允许把关键字定义成宏（g++ 只是没有报错）；
它也不能消除所有溢出，例如 `100000 * 100000` 中的两个常数仍是 `int`。哪里需要更宽的类型，就在哪里写 `ll` 或 `1LL`。

*命名冲突。* `using namespace std;` 之后，如果全局变量和标准库里的名字相同，使用它时会报
`reference to 'xxx' is ambiguous`。如果和 C 数学库里的全局函数同名，定义变量时就会报错，例如 Linux 上的
`'int y1 [10]' redeclared as different kind of entity`。下面这些名字在 `-std=c++20` 下会冲突，不要用作全局变量名：

#ftable(
  columns: (auto, 1fr),
  header: ([环境], [会冲突的全局名字]),
  [Windows 与 Linux],
  [`next`、`prev`、`count`、`hash`、`distance`、`size`、`data`、`rank`、`left`、`right`、`fill`、`swap`、
    `max`、`min`、`begin`、`end`、`ws`、`time`],
  [只在 Linux], [`y0`、`y1`、`yn`、`j0`、`j1`、`index`],
)

#tip[想用这类名字时，改名（如 `nxt`、`pre`、`cnt`、`rk`），或者把它们放进函数、结构体内部，
  局部变量不会与它们冲突。]

#pagebreak(weak: true)
== 读懂编译器报错 <sec:cpp-errors>

g++ 的报错格式是「文件:行:列: error: 说明」。*只看第一条 error*：后面的往往是第一条引起的连锁反应。
下表是 g++ 14 的报错原文，其他版本的措辞可能略有不同；Linux 上的引号是 `‘’`，含义相同：

#ftable(
  columns: (1.25fr, 1fr),
  header: ([报错原文], [常见原因与改法]),
  [`expected ',' or ';' before 'return'`], [上一行末尾少了分号],
  [`expected '}' at end of input`], [大括号没配对，少了 `}`],
  [`expected declaration before '}' token`], [多了一个 `}`],
  [`expected primary-expression before ';' token`], [表达式写了一半，如 `int a = ;`],
  [`'x' was not declared in this scope`], [变量没定义、拼错了名字，或定义在别的作用域里],
  [`'vec' does not name a type`], [类型名拼错，或少了 `#include` / `using namespace std;`],
  [`redeclaration of 'int a'`], [同一作用域里重复定义了同名变量],
  [`reference to 'next' is ambiguous`], [全局名字与标准库冲突，见 @sec:cpp-names],
  [`no match for 'operator<' (operand types are 'P' and 'P')`],
  [对结构体排序或放进 `set`，但没定义 `operator<`，见 @sec:cpp-struct],
  [`no matching function for call to 'max(long long int&, int)'`],
  [`max` / `min` 两个参数类型不同，写 `max(x, 0LL)`],
  [`too few arguments to function 'int f(int, int)'`], [调用时参数个数不对],
  [`'class std::vector<int>' has no member named 'push'`], [成员函数名写错，应为 `push_back`],
  [`cannot convert 'std::vector<int>' to 'int*'`], [类型不匹配，例如把 `vector` 当数组指针传],
  [`cannot bind non-const lvalue reference of type 'int&' to an rvalue`],
  [参数是 `int&`，却传了常量或表达式；改成 `const int&` 或按值传],
  [`lvalue required as left operand of assignment`], [给不能赋值的表达式赋值，如 `a + b = 3`],
  [`assignment of read-only variable 'n'`], [修改了 `const` 变量],
  [`undefined reference to 'f(int)'`], [链接错误：函数只声明了没写函数体，或名字、参数类型对不上],
)

下面这些是*警告*：程序能编译通过，但大多意味着代码有错，一定要看：

#ftable(
  columns: (1.25fr, 1fr),
  header: ([警告原文], [含义]),
  [`control reaches end of non-void function`], [有返回值的函数在某条路径上没写 `return`，运行时结果不可预测，常导致崩溃],
  [`format '%d' expects argument of type 'int', but argument 2 has type 'long long int'`],
  [`printf` / `scanf` 的格式符与变量类型不符],
  [`suggest parentheses around assignment used as truth value`], [`if (a = 2)`，多半是想写 `==`],
  [`narrowing conversion of 'x' from 'long long int' to 'int'`], [在 `{}` 初始化中把大类型放进小类型，可能截断；加 `-pedantic-errors` 时是错误],
  [`comparison of integer expressions of different signedness`], [`int` 和 `size()` 比较，注意 `size() - 1` 的问题],
  [`unused variable 'a'`], [定义了没用，可能是用错了变量],
)

#pagebreak(weak: true)
== 把代码写清楚 <sec:cpp-style>

比赛代码不是写完就扔的：调试时要反复读，队友要接手，赛后要整理成模板。写得清楚，查错就快。
下面的原则取自 Google 等开源社区的 C++ 代码规范，按比赛的情况做了取舍。

*格式统一。*
- 缩进统一用 4 个空格（或统一用 2 个），不要空格和 Tab 混用。
- 二元运算符两边加空格：`a + b * c`，`i < n`；逗号后面加空格。
- 大括号不单独占一行：`if (x) {`。循环体只有一行时可以不加大括号，但不要写成两行却不加括号。
- 一行只做一件事。`a[i] = b[j], i++, j++;` 这种逗号连写只用在两三个很短的赋值上。

*命名有意义。*
- 循环变量用 `i`、`j`、`k`，图论里用 `u`、`v`，这些约定俗成的短名字没有问题。
- 跨越很多行、含义不显然的变量要有名字：`dist`、`cnt`、`best`，而不是 `a2`、`tmp3`。
- 类型和结构体用大驼峰（`SegTree`），函数和变量用小驼峰或全小写（`addEdge`、`dist`），常量全大写（`MOD`）。
  同一份代码里保持一种风格。

*作用域尽量小。*
- 变量在第一次用到的地方定义，而不是全部堆在函数开头。
- 只有大数组和全局共享的结构才放在全局；多组数据时，全局变量最容易忘记清空。
- 一个函数只做一件事。`solve()` 超过五六十行时，把建图、预处理、求答案拆开。

*避免隐患。*
- 常量写成 `const`，不要在代码里到处写同一个 `200005`。
- 不用宏代替函数，不靠运算符优先级写不加括号的表达式。
- 不需要修改的引用参数加 `const`。
- 先写对，再写快：没有确认超时之前，不要为了常数把代码写得难以检查。

同一段代码，改写前后的对比：

```cpp
// 改写前：名字没有含义，一行塞了太多东西，看不出在算什么
int n,a[200005],s,m;
int main(){cin>>n;for(int i=1;i<=n;i++){cin>>a[i];s+=a[i];if(a[i]>m)m=a[i];}
cout<<s<<" "<<m;}
```

```cpp
// 改写后：变量有名字，全是负数时最大值也正确，和用 long long 避免溢出
int main() {
    int n;
    cin >> n;
    ll sum = 0, mx = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        sum += x;
        mx = max(mx, x);
    }
    cout << sum << ' ' << mx << '\n';
}
```

改写前的版本还藏着两个错误：`s` 是 `int`，和可能溢出；`m` 初始为 0，所有数都是负数时最大值会算错。
写清楚之后，这类问题一眼就能看出来。
