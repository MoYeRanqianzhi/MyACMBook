# 真题

第 18 章（国内真题选讲）和第 19 章（国际真题选讲）的题目。和 `code/` 不同，这里的题目可以随时增删，
不影响书里其他章节。

每道题一个文件夹，放在 `cn/`（国内赛）或 `intl/`（国际赛）下，文件夹名用 `<年份>-<赛事>-<题号>`，
例如 `cn/2023-ccpc-guilin-g/`：

- `problem.typ`：题目的全部正文。以 `#import "/book/theme/theme.typ": *` 开头，一个 `==` 标题（题名），
  下面依次是 `#problem-info`、题面（`#statement`；英文题面先放原文，再放译文）、题解和参考程序。
- `sol.cpp`：能通过原题的参考程序，书里用 `#code-file` 原样排出。
- `sol.test.cpp`：测试。把 `sol.cpp` 的 `main` 改名后包含进来，用题目样例和暴力解法在随机数据上对拍。

`cn/index.typ` 和 `intl/index.typ` 按书中顺序列出各题的 `problem.typ`；增删题目只改这两个文件。
`python tests/run.py` 会自动找到这里的测试，`python tests/run.py --quick problems` 只跑真题的测试。
