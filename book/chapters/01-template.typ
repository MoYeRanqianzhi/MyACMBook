#import "../theme/theme.typ": *

= 比赛模板

== 一行编译运行 <sec:oneline>

把源码 `a.cpp`、样例输入 `a.in` 和样例答案 `a.ans` 放在同一个目录下，然后根据自己使用的终端，
从下面选一条命令执行。每条命令只有一行，执行一次就会先编译，再用 `a.in` 作为输入运行程序，
最后和答案比对，或者直接显示输出。改完代码需要重新测试时，在终端里按上方向键调出这条命令，再按回车即可。

#titled-code[Linux Bash：编译、运行，并和答案比对][
```bash
g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a && ./a <a.in >a.out && diff -Zqs a.out a.ans
```
]

#titled-code[Linux Bash：编译、运行，只显示输出][
```bash
g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a && ./a <a.in >a.out && cat a.out
```
]

#titled-code[Windows cmd：编译、运行，并和答案比对][
```bat
g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a.exe&& a.exe<a.in>a.out&& fc /w a.out a.ans
```
]

#titled-code[Windows cmd：编译、运行，只显示输出][
```bat
g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a.exe&& a.exe<a.in>a.out&& type a.out
```
]

Windows PowerShell 不支持用 `<` 让程序从文件读入，所以没有这样的一行命令。需要用文件输入时，
先在 PowerShell 里输入 `cmd` 并回车，切换到 cmd，再使用上面 cmd 的命令；用完后输入 `exit`，
回到 PowerShell。如果只想编译后直接运行，在终端里手动输入数据，可以用下面这条命令。
它在 PowerShell 5.1 和 7 中都能使用；编译失败时，它不会去运行之前留下的旧 `a.exe`。

#titled-code[Windows PowerShell：编译、运行，手动输入][
```powershell
g++ -std=c++20 -O2 -Wall -Wextra a.cpp -o a.exe; if ($?) { .\a.exe }
```
]

命令中的 `&&` 表示前一步成功后才执行下一步。因此编译出错时，只会看到编译器的报错，程序不会运行；
程序运行时崩溃，也不会进行比对，这时可以按 @sec:exit-status 的方法查看程序的退出状态，判断崩溃的原因。

在 Bash 中，如果比对后输出 `Files a.out and a.ans are identical`，说明两个文件一致；
如果输出 `Files a.out and a.ans differ`，说明不一致。这条命令用了 `-Z`，会忽略行尾多余的空格，
也会忽略 Windows 换行（CRLF）和 Linux 换行（LF）的差别。在 cmd 中，输出 `FC: no differences encountered`
表示一致，否则会列出两个文件中不同的行。`/w` 让 `fc` 忽略行首和行尾的空白，并把行内连续的多个空白
当作一个空格；如果题目对空格有严格要求，就去掉 `/w` 再比一次。

== 开赛清单 <sec:contest-start>

#block(breakable: false)[
+ 建一个比赛用的目录并进入。把主模板（@tpl:acm）抄成 `main.cpp`，在 `solve()` 里先写「读一个整数并原样输出」。
+ 在终端里编译，确认没有错误和警告。运行程序，手动输入一个数，看输出是否相同；再把这个数写进 `in.txt`，
  用重定向运行一次。两种方式都正常，说明编译器和终端都能用。
+ 看清题目的评测语言、有没有多组数据。每道题单独保存一个源文件；调试时把样例和第一组出错的输入存成文件，
  不要被后面的数据覆盖。
]

Linux Bash：
```bash
mkdir contest
cd contest
# 写好 main.cpp 和 in.txt 后执行：
g++ -std=c++20 -O2 -Wall main.cpp -o a
./a
./a < in.txt
```

Windows cmd：
```bat
mkdir contest
cd contest
rem 写好 main.cpp 和 in.txt 后执行：
g++ -std=c++20 -O2 -Wall main.cpp -o a.exe
a.exe
a.exe < in.txt
```

PowerShell 中运行当前目录下的程序要写 `.\a.exe`。不用文件、在终端里手动输入时，输完要告诉程序「输入结束」：
Linux 在新的一行按 Ctrl+D；Windows 在新的一行按 Ctrl+Z，再按回车。Ctrl+C 是强行终止程序，不是结束输入。
题目先给出数据个数时，程序读够就停，不需要这一步。

== 工具链与命令行 <sec:toolchain>

=== 编译选项

#ftable(columns: (1.8fr, 1.3fr, 1.6fr), header: ([选项], [作用], [什么时候用]),
  [`-o a` 或 `-o a.exe`], [指定生成的程序文件名], [每次都写上，免得运行到上次编译留下的旧程序],
  [`-std=c++11` / `-std=c++14` / `-std=c++17` / `-std=c++20` / `-std=c++23`],
  [按指定的 C++ 标准编译], [本书用 C++20；按比赛支持的版本选],
  [`-std=gnu++11` / `-std=gnu++14` / `-std=gnu++17` / `-std=gnu++20` / `-std=gnu++23`],
  [同一标准，另外允许 GNU 扩展语法], [与对应的 `c++XX` 是同一个标准，比赛里两者通用],
  [`-O2`], [开启 O2 级优化], [测运行时间时一定要加，大多数评测机也用它],
  [`-Wall`], [开启常用的警告], [一直开着；它并不包含全部警告],
  [`-Wextra`], [开启 `-Wall` 之外的一些警告], [与 `-Wall` 一起用],
  [`-Wshadow`], [内层变量与外层变量同名时警告], [怀疑用错了同名变量时],
  [`-g`], [保留调试信息], [用调试器找崩溃位置时，常与 `-O0` 一起用],
  [`-DLOCAL`], [定义宏 `LOCAL`], [让 `#ifdef LOCAL` 里的调试代码只在本地生效],
  [`-D_GLIBCXX_DEBUG`], [让 STL 容器检查越界和失效的迭代器], [本地查错用，程序会慢很多],
  [`-fsanitize=address,undefined`], [运行时检查内存越界、释放后使用和部分未定义行为],
  [只能在 Linux 上用，MinGW 不支持],
  [`-Wl,--stack=268435456`], [Windows 下把栈设为 256 MiB],
  [本地运行深递归时用。Linux 改用 #box[`ulimit -s unlimited`]，它是终端命令，不是编译选项],
  [`-static`], [静态链接], [一般不需要；程序在别的机器上缺运行库时用],
  [`-fsyntax-only`], [只检查语法，不生成程序], [快速看有没有编译错误],
)

#tip[能改成迭代的深递归尽量改。需要在本地运行深递归时，Linux 先执行 `ulimit -s unlimited`，Windows 编译时加
  `-Wl,--stack=268435456`。这两种办法只对自己运行的程序有效，评测机的栈大小由比赛环境决定。]

`gnu++XX` 和 `c++XX` 是同一个标准，只是多允许一些 GNU 扩展；评测系统里的「GNU G++20」「gnu++20」按 C++20
对待即可。不写 `-std` 时，编译器用自己的默认标准，各版本不同：g++ 6 到 10 默认是 `gnu++14`，g++ 11 到 14 默认是 `gnu++17`。
要确认当前是哪个标准，打印 `__cplusplus` 的值，对照下表：

#ftable(columns: (1fr, 1fr, 1fr), header: ([标准], [GNU 模式], [`__cplusplus`]),
  [`c++11`], [`gnu++11`], [`201103L`],
  [`c++14`], [`gnu++14`], [`201402L`],
  [`c++17`], [`gnu++17`], [`201703L`],
  [`c++20`], [`gnu++20`], [`202002L`],
  [`c++23`], [`gnu++23`], [`202302L`],
)
较老的编译器在标准定稿之前就支持其中一部分，给出的数值会介于两行之间：比 `201703L` 大但小于 `202002L`，说明已经能用 C++20 的部分特性。

日常编译用下面的命令，第一行用于 Linux，第二行用于 Windows（cmd 和 PowerShell 写法相同）：
```sh
g++ -std=c++20 -O2 -Wall -Wextra main.cpp -o a
g++ -std=c++20 -O2 -Wall -Wextra main.cpp -o a.exe
```

程序崩溃时，先找一组能复现的小输入，再用下面的命令重新编译运行。Linux 用第一行，越界等错误会直接报告出错的位置；
Windows 用第二行，它只能查出 STL 容器的越界，查不出普通数组的越界。
```sh
g++ -std=c++20 -O0 -g -DLOCAL -fsanitize=address,undefined main.cpp -o a
g++ -std=c++20 -O0 -g -DLOCAL -D_GLIBCXX_DEBUG main.cpp -o a.exe
```

#block(breakable: false)[
=== 运行与重定向 <sec:redirect>

`<` 让程序从文件读入，`>` 把程序的输出写进文件（文件已存在时会被覆盖），`cerr` 的输出仍显示在终端上。
输入、输出两个文件名千万不要写反，否则输入文件会被清空。

#ftable(columns: (1fr, 2.7fr), header: ([终端], [命令]),
  [Linux Bash], [`./a < a.in > a.out`],
  [Windows cmd], [`a.exe < a.in > a.out`],
  [Windows PowerShell], [`cmd /c "a.exe < a.in > a.out"`],
)
]

PowerShell 不支持 `<`，所以借 `cmd /c` 执行整条命令。这样做还避开了一个坑：Windows PowerShell 5.1 用 `>`
保存程序输出时，会把文件转成带 BOM 的 UTF-16 编码，和答案比对时处处不同；交给 cmd 处理就没有这个问题。
PowerShell 7.4 起，`>` 不再改动程序输出的编码。

也可以让程序自己打开输入文件。在 `main()` 开头、第一次读入之前加上下面几行，编译时加 `-DLOCAL` 就从 `a.in`
读入；提交时不加 `-DLOCAL`，这几行不起作用。不要把 `freopen` 写到 `#ifdef LOCAL` 外面，否则评测时程序会去读
一个不存在的文件。
```cpp
#ifdef LOCAL
    if (!freopen("a.in", "r", stdin)) return 1;
#endif
```

=== 比较输出

`diff` 不加参数时，没有任何输出就表示两个文件完全相同。有差异时，以 `<` 开头的行来自第一个文件（`a.out`），
以 `>` 开头的行来自第二个文件（`a.ans`）。`-y` 把两个文件左右并排显示。`cmp` 逐个字节比较，只报告第一处不同。
```bash
diff a.out a.ans
diff -b a.out a.ans
diff -w a.out a.ans
diff --strip-trailing-cr a.out a.ans
diff -y a.out a.ans
cmp a.out a.ans
```

`-b` 把连续的多个空白看作一个，`-w` 完全忽略空白，`--strip-trailing-cr` 忽略 Windows 换行多出的 `\r`。
最后一行末尾有没有换行也会造成差异。忽略空白后相同不等于逐字节相同，题目对格式要求严格时要再比一次。

cmd 用 `fc` 比较：一致时输出 `FC: no differences encountered`，不一致时成对列出两个文件中不同的部分。
`/w` 忽略行首行尾的空白，并把行内连续的空白当作一个空格；`/n` 显示行号。
```bat
fc a.out a.ans
fc /w a.out a.ans
fc /n a.out a.ans
```

PowerShell 里的 `fc` 是另一个命令的别名，不能用来比较文件。可以用下面的命令逐行比较（区分大小写）：
结果中 `<=` 表示只在 `a.out` 中出现的行，`=>` 表示只在 `a.ans` 中出现的行。它不检查换行符，行的顺序不同时
也可能发现不了；需要严格比较时用 cmd 的 `fc`。
```powershell
Compare-Object @(Get-Content a.out) @(Get-Content a.ans) -CaseSensitive
```

=== 退出状态与运行时间 <sec:exit-status>

程序结束后马上查看退出状态，中间不要执行别的命令，否则看到的是那条命令的状态。`0` 表示程序正常结束，
并不说明答案正确；不是 `0` 时，先看是不是程序自己返回了非零值，再按下表找崩溃的原因。
#ftable(columns: (1fr, 2.7fr), header: ([终端], [查看上一个程序的退出状态]),
  [Linux Bash], [`echo $?`],
  [Windows cmd], [`echo %errorlevel%`],
  [Windows PowerShell], [`$LASTEXITCODE`],
)

#ftable(columns: (1.05fr, 2fr, 1.7fr), header: ([环境], [退出状态], [含义与排查方向]),
  [Windows], [`3221225477`（`0xC0000005`）], [非法访问内存：空指针、下标越界],
  [Windows], [`3221225725`（`0xC00000FD`）], [栈溢出：递归太深、局部数组太大],
  [Windows], [`3221225620`（`0xC0000094`）], [整数除以零：检查除数从哪来、集合是否为空],
  [Linux Bash], [`139`（`SIGSEGV`）], [非法访问内存，也可能是栈溢出],
  [Linux Bash], [`136`（`SIGFPE`）], [算术错误，最常见的是整数除以零],
  [Linux Bash], [`134`（`SIGABRT`）], [程序主动中止，例如 `assert` 失败],
)
cmd 和 PowerShell 有时把 Windows 的状态码显示成负数，换成十六进制后与表中相同。Linux 上程序被信号终止时，
退出状态是 128 加信号编号。

测运行时间：
```bash
time ./a < a.in
```
```powershell
Measure-Command { cmd /c "a.exe < a.in > a.out" }
```
Bash 看 `real` 一行；PowerShell 看 `TotalMilliseconds`，其中包含启动 cmd 的时间。计时要用接近数据上限的输入
文件，不要手动输入。

== VS Code <sec:vscode>

赛场电脑上常装有 VS Code。它本身只是编辑器：编译和运行靠 g++，断点调试靠 gdb，微软出的「C/C++」扩展负责把 gdb 接进界面。
赛场一般不能联网，没装的扩展也装不上。所以开赛后先按 Ctrl+Shift+X 打开扩展列表，看「C/C++」是否已经安装：
装了，就按本节配置断点调试；没装，就只用它写代码，在终端里编译运行，需要调试时用本节最后的 gdb 命令。

=== 常用快捷键

下表是 Windows 和 Linux 上的默认快捷键，两者不同时分别写出。忘了某个快捷键时，按 Ctrl+Shift+P 打开命令面板，
输入命令名称的一部分（例如「format」「terminal」）查找，列表右侧会显示它的快捷键。

#ftable(columns: (1.25fr, 2fr, 1.25fr, 2fr), header: ([快捷键], [作用], [快捷键], [作用]),
  [Ctrl+S], [保存。编译前一定先保存，否则编译的还是旧代码], [Ctrl+Shift+B], [运行默认的编译任务（见下文的配置）],
  [Ctrl+N], [新建文件], [F5], [开始调试；停在断点时，继续运行],
  [Ctrl+P], [输入文件名，打开当前文件夹里的文件], [Shift+F5], [停止调试],
  [Ctrl+Tab], [在打开的文件之间切换], [Ctrl+Shift+E], [在左侧显示当前文件夹里的文件],
  [Ctrl+W], [关闭当前文件], [F9], [在光标所在行设置或取消断点],
  [Ctrl+\\], [左右分屏，同时看两个文件], [F10], [单步跳过：执行当前行，不进入它调用的函数],
  [Ctrl+B], [显示或隐藏左侧边栏], [F11], [单步进入：进入当前行调用的函数],
  [Ctrl+= \ Ctrl+-], [放大、缩小界面], [Shift+F11], [单步跳出：执行完当前函数，回到调用它的地方],
  [Ctrl+\`], [打开或关闭终端], [Ctrl+F \ Ctrl+H], [在当前文件里查找、替换],
  [Ctrl+Shift+\`], [再新建一个终端], [F3 \ Shift+F3], [跳到下一个、上一个查找结果],
  [Ctrl+/], [注释或取消注释当前行；选中多行时一起处理], [Ctrl+G], [按行号跳转，对照编译报错的行号时用],
  [Ctrl+X \ Ctrl+C], [不选中任何内容时，剪切、复制整行], [Ctrl+D], [选中光标处的单词；再按一次，加选下一个相同的词，可以一起修改],
  [Alt+↑ \ Alt+↓], [把当前行上移、下移], [Alt+单击], [多放一个光标，几处同时输入],
  [Ctrl+Shift+K], [删除当前行], [F12], [跳到函数或变量的定义（需要 C/C++ 扩展）],
  [Ctrl+Enter], [在下方插入一个空行], [F2], [给变量改名，所有用到它的地方一起改（需要 C/C++ 扩展）],
  [Ctrl+\] \ Ctrl+\[], [增加、减少当前行的缩进], [Shift+Alt+F], [格式化整个文件；Linux 上是 Ctrl+Shift+I（需要 C/C++ 扩展）],
  [Ctrl+Shift+\\], [跳到与之匹配的括号], [Ctrl+V], [在终端里粘贴；Linux 上是 Ctrl+Shift+V],
  [Ctrl+Z], [撤销], [Ctrl+Y], [重做],
)

不想每次都按 Ctrl+S，可以在菜单「文件」中勾选「自动保存」。在终端里，Linux 上的 Ctrl+C 是终止程序，复制要按 Ctrl+Shift+C。

=== 没有配置文件时

VS Code 按文件夹读取配置，所以要用菜单「文件」→「打开文件夹」打开整个比赛目录，不能只打开单个文件。
在这个目录下新建一个名为 `.vscode` 的文件夹，放进下面两个文件：`tasks.json` 规定怎样编译，`launch.json` 规定怎样调试。
两个文件对目录里的每个源文件都适用，编译和调试的总是当前正在编辑的那一个。

#block(breakable: false)[
#code-file("/code/template/vscode/tasks.json", title: ".vscode/tasks.json：按 Ctrl+Shift+B 编译当前文件", lang: "json")
]

`${file}` 是当前文件的完整路径，`${fileDirname}` 是它所在的目录，`${fileBasenameNoExtension}` 是去掉扩展名的文件名。
所以编辑 `a.cpp` 时，会在同一目录下生成 `a.exe`。Linux 上程序名带 `.exe` 也能正常运行，在终端里写 `./a.exe`。
这里用 `-O0 -g` 编译，调试时变量和行号才能一一对上；测运行时间时，仍然用 @sec:toolchain 中带 `-O2` 的命令。

#block(breakable: false)[
#code-file("/code/template/vscode/launch.json", title: ".vscode/launch.json：按 F5 编译并调试当前文件", lang: "json")
]

`preLaunchTask` 指向 `tasks.json` 中名为 `build` 的任务，所以按 F5 会先编译，编译成功后再开始调试。
编译失败时，VS Code 会弹出提示，这时先看终端里的报错，不要选择继续调试，否则调试的是上次编译出的旧程序。
`setupCommands` 这一项让 gdb 把 `vector`、`map` 等容器显示成元素列表，而不是一堆内部指针。
如果调试时提示找不到 gdb，先在终端里查出它的路径（cmd 用 `where gdb`，Linux 用 `which gdb`），
再在 `"MIMode": "gdb",` 下面加一行，例如 `"miDebuggerPath": "C:/mingw64/bin/gdb.exe",`。

调试时不方便在终端里手动输入，尤其在 Windows 上，程序的输出显示在「调试控制台」里，那里不能给程序输入数据。
所以让程序从文件读入：任务里已经加了 `-DLOCAL`，在 `main` 开头写上 @sec:redirect 中带 `freopen` 的三行，
调试时就会从当前目录的 `a.in` 读入，提交时这三行不起作用。

=== 断点调试

+ 在想让程序停下的那一行，单击行号左侧的空白处，或者把光标放在这一行按 F9。出现红点，就是设好了断点。
+ 按 F5。程序编译后开始运行，执行到断点所在的行时停下，停下时这一行还没有执行，它会被高亮显示。
+ 左侧「变量」窗格列出当前函数里的变量，`vector` 可以展开看每个元素；把鼠标停在代码里的变量上，也会显示它的值。
  「监视」窗格可以添加表达式，例如 `v[i] + 1`；`*a@10` 显示数组或指针 `a` 开头的 10 个元素。每走一步，这些值都会重新计算。
+ 按 F10 往下执行一行，F11 进入这一行调用的函数，Shift+F11 执行完当前函数并回到调用它的地方，
  F5 继续运行到下一个断点。
+ 只想在某次循环停下时，右键单击红点，选择「编辑断点」，输入条件，例如 `i == 5`，回车。
  只有条件成立时程序才会停下，适合错误出现在循环第几千次的情况。
+ 程序崩溃时，不用设断点，直接按 F5：程序会停在出错的那一行。左侧「调用堆栈」窗格从上到下列出当前函数和调用它的各层函数，
  单击其中一层，就能看到那一层的代码位置和变量。

#warn[条件断点要设在循环体那一行。如果写成 `for (...) s += v[i];` 挤在一行里，断点只在进入循环时停一次，
条件也只检查一次；把循环体换到下一行，再在那一行设断点。另外，`v.size()` 这样的成员函数调用在监视窗格里可能
显示 `Cannot evaluate function`，直接展开 `v` 看长度即可。改了代码之后要重新按 F5，正在调试的程序不会自动更新。]

=== 没有 C/C++ 扩展时：在终端里用 gdb

先用 `-O0 -g` 编译，再用 gdb 启动程序，然后在 `(gdb)` 提示符后逐条输入下表中的命令：
```sh
g++ -std=c++20 -O0 -g -DLOCAL a.cpp -o a.exe
gdb a.exe
```

#ftable(columns: (1.3fr, 2.7fr), header: ([命令], [作用]),
  [`run` \ `run < a.in`], [运行程序；第二种从文件读入，Windows 上的 gdb 也支持。可以缩写为 `r`],
  [`break 25` \ `break solve` \ `break 25 if i == 5`], [在第 25 行、在函数 `solve` 的入口设断点，或者设条件断点。可以缩写为 `b`],
  [`next` \ `step` \ `finish`], [单步跳过、单步进入、执行完当前函数。前两个可以缩写为 `n`、`s`],
  [`continue`], [继续运行到下一个断点。可以缩写为 `c`],
  [`print x` \ `print *a@10`], [打印表达式的值；`vector` 会显示全部元素；第二种打印数组 `a` 开头的 10 个元素。可以缩写为 `p`],
  [`display x` \ `info locals`], [以后每次停下都自动打印 `x`；打印当前函数里的全部局部变量],
  [`bt` \ `frame 1`], [程序崩溃后显示调用栈，每层标有编号和行号；切换到第 1 层，查看调用者的变量],
  [`delete` \ `quit`], [删除全部断点；退出 gdb。可以缩写为 `d`、`q`],
)
直接按回车会重复上一条命令，连续单步时很方便。

#block(breakable: false)[
== 主模板 <tpl:acm>

#code-file("/code/template/acm.cpp", prefix: "acm", title: "主程序")
]

#ftable(columns: (0.65fr, 4fr), header: ([行号], [作用]),
  [1], [包含 GNU C++ 的全部标准库头文件。],
  [2], [直接使用标准库里的名字，不必写 `std::`。],
  [4–6], [`ll`、`ull`、`pii` 分别是 `long long`、`unsigned long long`、`pair<int, int>` 的简写。],
  [7], [`all(v)` 展开成 `v.begin(), v.end()`，例如 `sort(all(v))`。`v` 会出现两次，不要传 `f()` 这种有副作用的表达式。],
  [8], [`sz(v)` 把容器大小转成 `int`，避免有符号数与无符号数比较。],
  [10–11], [两种「无穷大」：`INF` 约 $1.06 times 10^9$，`LINF` 约 $4.6 times 10^18$，两个相加都不会溢出。],
  [12], [默认模数 $10^9 + 7$，题目给别的模数时改这里。],
  [14–16], [`solve()` 处理一组数据，题目的逻辑写在这里。多组数据时，全局变量不会自动清空。],
  [18–20], [`main()` 是程序入口；第 19、20 行加速输入输出。],
  [22–24], [默认只有一组数据；题目第一行给出组数时，去掉第 23 行的 `//`。],
  [25], [返回 `0` 表示正常结束。],
)

== 输入输出 <sec:contest-io>

=== 标准流

默认用 `cin`、`cout`，加上主模板里的两行加速。换行写 `'\n'`；`endl` 除了换行还会刷新输出缓冲区，输出量大时
明显变慢。交互题例外：每次输出询问后都要刷新（`cout << flush` 或 `endl`），再读取回答。加速之后，不要在同一个
程序里混用 `scanf` / `printf` 和 `cin` / `cout`。

不知道有多少个数、要一直读到输入结束时，把读入写在循环条件里。到达文件末尾，或者遇到不是整数的内容时，
循环结束：
```cpp
int x;
while (cin >> x) {
    // 能进入循环体，说明 x 读入成功
}
```

#block(breakable: false)[
读完一个数以后，如果要读*下一行*整行文本，要先跳过这一行剩下的字符和换行符：
```cpp
int n;
string line;
if (cin >> n) {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, line);
}
```
`getline` 读到换行为止，换行符本身被丢掉，不放进 `line`；遇到空行就读到空字符串。另一种写法
`getline(cin >> ws, line)` 会先跳过所有空白，包括空行和行首空格，只在这些空白可以丢掉时使用。
]

#block(breakable: false)[
=== 快读 <tpl:fio>

输入有几百万个数、读入时间成为瓶颈时，用下面的快读。它一次读入一大块数据到缓冲区，再逐个字符解析。
#code-file("/code/template/fio.cpp", prefix: "fio", title: "缓冲输入", note: [与输入长度成正比])
#usage[放在 `solve()` 前面。用法和 `cin` 相同：`fin >> n;`，或者连着读 `fin >> x >> s >> ch;`。
  `string` 读到空白为止，`char` 读下一个非空白字符。只能读整数，不能读小数；整数可以带负号，不能带正号。]
#warn[用了 `fin` 就不要再用 `cin` 或 `scanf` 读输入。它不能判断输入是否结束，所以不能写 `while (fin >> x)`，
  组数未知的题改用 `cin`。读入的数必须在变量类型的范围内，也不能是该类型的最小值（如 `int` 的 $-2^31$）。]
]

#block(breakable: false)[
=== 128 位整数 <tpl:i128>

两个 `long long` 相乘可能超出 `long long` 的范围。只要结果在约 $1.7 times 10^38$ 以内，就可以用 g++ 在 64 位环境下
提供的 `__int128`，不必写高精度。
#code-file("/code/template/i128.cpp", prefix: "i128", title: "十进制读写", note: [与位数成正比])
#usage[放在主模板的常量后面。`__int128 x = read128();` 读入一个十进制整数（可以带负号，不能带正号）；
  `print128(x);` 输出，不带空格和换行。相乘时先转换再乘：`(__int128)a * b`；写成 `(__int128)(a * b)` 时，
  乘法在转换之前就已经溢出了。]
#warn[`__int128` 不能用 `cin`、`cout`、`printf` 直接读写，必须用这两个函数。它们不支持最小值 $-2^127$。]
]

=== `printf` / `scanf` 格式速查

`printf` 传变量的值，`scanf` 传变量的地址（加 `&`；字符数组名本身就是地址，不用加）。`scanf` 返回成功读入的项数。
#ftable(columns: (0.85fr, 1.45fr, 1.95fr), header: ([格式], [`printf` 的参数], [`scanf` 的参数与注意事项]),
  [`%d`], [`int`], [`int*`，如 `&x`],
  [`%lld`], [`long long`], [`long long*`],
  [`%llu`], [`unsigned long long`], [`unsigned long long*`],
  [`%f`], [`double`（`float` 也可以）], [读 `float` 用 `%f`，读 `double` 要用 `%lf`],
  [`%.10f`], [`double`，保留 10 位小数], [只用于输出],
  [`%Lf`], [`long double`], [`long double*`；MinGW 下见下面的提醒],
  [`%s`], [字符串（`char` 数组）], [读一个不含空白的单词。`char buf[32]` 用 `%31s` 限制长度，留一位给结尾的 `\0`],
  [`%c`], [一个字符], [会读入空格和换行；写成 `" %c"`（前面加空格）先跳过空白],
  [`%x`], [`unsigned int`，十六进制], [`unsigned int*`，输入可以带 `0x`],
)

#warn[不要用 `%f` 输出 `long double`。旧版 MinGW 中即使用 `%Lf` 也可能输出错误的值，用之前先测试；
  更稳妥的是 `cout << fixed << setprecision(10) << x;`。]

#block(breakable: false)[
== 调试 <sec:contest-debug>

在文件开头加下面几行。编译时加 `-DLOCAL`，`dbg(x)` 会把表达式和它的值打印到标准错误；不加时 `dbg` 什么也不做，
提交前不用删除。`#x` 把表达式原样变成字符串，例如 `dbg(a[i])` 打印 `a[i] = 5`。
```cpp
#ifdef LOCAL
#define dbg(x) (cerr << #x << " = " << (x) << '\n')
#else
#define dbg(x) ((void)0)
#endif
```
]
被打印的类型要支持 `<<`。`cerr` 的输出不会进入 `a.out`，适合打印组号、下标和中间结果，但打印太多会拖慢程序。
不要写 `dbg(++i)`：提交时 `dbg` 不执行，`i` 就不会加一。

`assert(0 <= i && i < n);` 检查一个应当永远成立的条件；条件不成立时程序立即中止，并报告出错的行号。
不要把读入、赋值、自增写在 `assert` 里：定义了 `NDEBUG` 时，整条 `assert` 都会被删掉。

打印和 `assert` 都不够用时，可以用断点调试，一行一行执行并查看变量，做法见 @sec:vscode。

== 随机数、方向与循环 <sec:contest-small-templates>

#block(breakable: false)[
=== 随机整数与打乱 <tpl:rng>
#code-file("/code/template/rng.cpp", prefix: "rng", title: "随机数")
#usage[放在主模板的常量后面。`ll x = rnd(-5, 5);` 在闭区间 $[-5, 5]$ 内均匀地随机取一个整数（左端点不能大于
  右端点）；`shuffle(all(v), rng);` 把 `v` 随机打乱。种子取自当前时间，每次运行结果不同；对拍时想要固定的结果，
  在第一次使用前调用 `rng.seed(123);`。]
]

=== 网格方向 <tpl:dir>
#code-file("/code/template/dir.cpp", prefix: "dir", title: "四方向与八方向")
#usage[放在主模板的常量后面。行号向下增大、列号向右增大；`k = 0, 1, 2, 3` 依次是上、右、下、左，`k` 取到 7
  则再加上四个斜方向。走一步之前先检查是否出界，下标从 0 开始时写
  #box[`0 <= nx && nx < n && 0 <= ny && ny < m`]。]

=== 计数循环 <tpl:fori>
#code-file("/code/template/fori.cpp", prefix: "fori", title: "从 0 数到 n - 1")
#usage[写在函数里。`i` 依次取 `0` 到 `n - 1`；`n = 0` 时一次也不执行。]

=== 范围循环 <tpl:fors>
#code-file("/code/template/fors.cpp", prefix: "fors", title: "遍历容器")
#usage[写在函数里，依次访问容器 `a` 的每个元素。`x` 是元素的引用，修改 `x` 就是修改容器里的元素；只读时写成
  `const auto& x`。`vector<bool>` 例外，要写 `auto&& x`。]
#warn[遍历 `vector` 的过程中不要插入或删除元素：容器可能重新分配内存，正在用的引用和迭代器会随之失效。]

== 对拍 <sec:stress>

对拍用来找自己程序的错：写一个慢但肯定正确的暴力程序，用随机生成的小数据同时运行两个程序，比较输出，
直到找到一组结果不同的数据。拿到这组数据后手算一遍，就能判断是谁错了。对拍全部通过只说明这些数据上没有出错，
不等于程序一定正确。

#block(breakable: false)[
=== 数据生成器 <tpl:gen>
#code-file("/code/template/gen.cpp", prefix: "gen", title: "按种子生成数据")
]

#usage[单独保存为 `gen.cpp`。随机种子来自第一个命令行参数（脚本会传入轮号），不给参数时用 1。示例输出两行：
  第一行是 1 到 10 之间的 `n`，第二行是 `n` 个 1 到 100 之间的整数。另有三个工具函数：`randPerm(n)` 返回
  1 到 `n` 的随机排列；`randTree(n)` 返回一棵点编号为 1 到 `n` 的随机树的全部边；`randStr(n, 'a', 'c')` 返回
  长度为 `n`、每个字符在 `a` 到 `c` 之间的随机字符串。]
#tip[按题目的输入格式改写生成部分。除了随机数据，还要专门造最小的数据、所有数都相等的数据、取值在上下限的数据，
  以及链、菊花这类特殊形状的树。]

=== 参考程序 <tpl:brute>
#code-file("/code/template/brute.cpp", prefix: "brute", title: "暴力程序骨架")
#usage[单独保存为 `brute.cpp`。示例读入 `n` 和 `n` 个数，输出它们的和。换题时改成题目的暴力解法，越简单、
  越容易确认正确越好。要测的程序保存为 `sol.cpp`，输入输出格式与它相同。]

=== 对拍脚本

把 `sol.cpp`、`brute.cpp`、`gen.cpp` 和脚本放在同一个目录。cmd 下运行 `stress.bat`，Bash 下运行
#box[`bash stress.sh`]。脚本依次用种子 1 到 100 生成数据，比较两个程序的输出，发现不同就停下：`stress.in`
是那组输入，`stress.out` 是 `sol` 的输出，`stress.ans` 是 `brute` 的输出。先把 `stress.in` 另存一份再调试，
重新运行脚本会覆盖它。如果题目允许多种正确答案，要把比较改成检查答案是否合法。

#block(breakable: false)[
#code-file("/code/template/stress.bat", title: "Windows cmd", lang: "bat")
]
#block(breakable: false)[
#code-file("/code/template/stress.sh", title: "Bash", lang: "bash")
]

脚本的退出状态：全部一致为 `0`，发现差异为 `1`，编译或运行出错为 `2`。某一轮卡住不动时按 Ctrl+C 中断，
通常是某个程序陷入了死循环，或者暴力程序太慢。

== 数据范围与复杂度 <sec:complexity-budget>

先按时间限制估算运算次数。每秒 $10^8$ 到 $3 times 10^8$ 次简单运算只是粗略的参考：取模、哈希、随机访问内存
和大量读入都更慢。多组数据时把各组的运算量加起来算；内存另外估算。
#ftable(columns: (1fr, 1.3fr, 2.55fr), header: ([规模 $n$], [能承受的复杂度], [典型做法]),
  [约 10], [$O(n!)$], [枚举全排列（$10! approx 3.6 times 10^6$）],
  [约 20], [$O(n 2^n)$], [子集枚举、状压 DP；注意状态数组的内存],
  [约 40], [$O(2^(n/2) log (2^(n/2)))$], [折半搜索：两半分别枚举，排序后合并],
  [约 400], [$O(n^3)$], [Floyd、区间 DP],
  [约 $10^4$], [$O(n^2)$ 已接近上限], [两重循环、简单 DP；时间紧时想 $O(n log n)$ 的做法],
  [约 $10^5$ 到 $10^6$], [$O(n log n)$ 或 $O(n)$], [排序、二分、树状数组、线段树],
  [约 $10^7$ 以上], [$O(n)$ 且常数小], [单遍扫描、线性筛；先算好读入量和数组占的内存],
)

#block(breakable: false)[
== 提交前检查清单 <sec:submit-check>

+ 核对评测语言、数据组数、下标从 0 还是 1 开始、区间开闭；多组数据时，每组开始前清空容器、标记和答案。
+ 跑通样例，再试最小数据和最大数据；检查负数、无解、并列的情况和输出顺序。
+ 检查中间结果会不会溢出、负数取模、除以零；去掉 `-DLOCAL` 重新编译，确认要提交的就是这份代码。
#ftable(columns: (0.72fr, 3.8fr), header: ([结果], [优先排查]),
  [RE], [用能复现的小数据运行查错版（@sec:toolchain 中的命令）。检查空容器取元素、下标越界、迭代器失效、
    除以零、递归太深、局部数组太大。],
  [WA], [对拍找反例；手算边界、重复元素、并列、负数和多组数据。检查输出的行数、精度和顺序。],
  [TLE], [用最大的数据计时，估算循环总次数。检查二分是否每次都缩小范围、BFS 是否重复入队、是否每行都用
    `endl` 刷新输出。],
  [MLE], [把每个数组的元素个数乘以每个元素的字节数再相加。别忘了无向图的边要存两份，还有 DP 的每一层、
    容器的额外开销和递归用的栈。],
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

#ftable(columns: (50pt, 1fr, 76pt, 8pt, 54pt, 1fr, 76pt),
  header: ([前缀], [用途], [位置], [], [前缀], [用途], [位置]),
  [`acm`], [比赛主程序], tpl-where("acm", [比赛模板]), [], [`scc`], [强连通分量], tpl-where("scc", [图论进阶]),
  [`fio`], [缓冲快读], tpl-where("fio", [比赛模板]), [], [`kuhn`], [二分图最大匹配], tpl-where("kuhn", [图论进阶]),
  [`i128`], [128 位整数读写], tpl-where("i128", [比赛模板]), [], [`dinic`], [最大流], tpl-where("dinic", [图论进阶]),
  [`rng`], [随机整数与打乱], tpl-where("rng", [比赛模板]), [], [`mcmf`], [最小费用最大流], tpl-where("mcmf", [图论进阶]),
  [`dir`], [网格方向], tpl-where("dir", [比赛模板]), [], [`lis`], [最长严格上升子序列], tpl-where("lis", [动态规划]),
  [`fori`], [计数循环], tpl-where("fori", [比赛模板]), [], [`mint`], [取模整数], tpl-where("mint", [数论]),
  [`fors`], [范围循环], tpl-where("fors", [比赛模板]), [], [`qpow`], [快速幂与组合数], tpl-where("qpow", [数论]),
  [`gen`], [对拍数据生成器], tpl-where("gen", [比赛模板]), [], [`exgcd`], [扩欧、逆元、同余方程], tpl-where("exgcd", [数论]),
  [`brute`], [对拍参考程序], tpl-where("brute", [比赛模板]), [], [`pollard`], [素性判断与因数分解], tpl-where("pollard", [数论]),
  [`chash`], [防卡哈希], tpl-where("chash", [STL 容器手册]), [], [`sieve`], [线性筛与欧拉函数], tpl-where("sieve", [数论]),
  [`pbds`], [可查排名的有序集合], tpl-where("pbds", [算法与库函数手册]), [], [`mat`], [矩阵快速幂], tpl-where("mat", [组合数学、线性代数与博弈]),
  [`bs`], [整数二分], tpl-where("bs", [基础算法]), [], [`ntt`], [取模多项式乘法], tpl-where("ntt", [多项式与变换]),
  [`dsu`], [并查集], tpl-where("dsu", [基础数据结构]), [], [`kmp`], [前缀函数与字符串匹配], tpl-where("kmp", [字符串]),
  [`bit`], [树状数组], tpl-where("bit", [基础数据结构]), [], [`zfunc`], [Z 函数], tpl-where("zfunc", [字符串]),
  [`seg`], [区间加与区间和], tpl-where("seg", [基础数据结构]), [], [`shash`], [子串哈希], tpl-where("shash", [字符串]),
  [`lseg`], [通用懒标记线段树], tpl-where("lseg", [基础数据结构]), [], [`manacher`], [回文半径], tpl-where("manacher", [字符串]),
  [`st`], [静态区间最值], tpl-where("st", [基础数据结构]), [], [`trie`], [字典树], tpl-where("trie", [字符串]),
  [`dij`], [非负权最短路], tpl-where("dij", [图论基础]), [], [`acam`], [多模式字符串匹配], tpl-where("acam", [字符串]),
  [`topo`], [拓扑排序], tpl-where("topo", [图论基础]), [], [`sam`], [后缀自动机], tpl-where("sam", [字符串]),
  [`lca`], [倍增求最近公共祖先], tpl-where("lca", [树上问题]), [], [`geo`], [点、叉积、凸包与面积], tpl-where("geo", [计算几何]),
  [`hld`], [重链剖分], tpl-where("hld", [树上问题]), [], [], [], [],
)
]
