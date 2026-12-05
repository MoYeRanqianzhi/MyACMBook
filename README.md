# MyACMBook（墨叶比赛用书）

一本为 ICPC / CCPC 比赛现场设计的打印版速查手册：开头是比赛模板、C++ 语法速查与 STL / 库函数手册，
后面按由浅入深的顺序收录各类算法模板与解题技巧。正文黑色、代码彩色高亮，黑白打印也能分辨。

## 构建

每次推送 `vX.Y.Z` 形式的 tag，GitHub Actions 会编译全书并发布到 Releases，直接下载 PDF 即可。

自己编译需要 [Typst](https://typst.app) 0.13 和书中用到的字体：思源宋体、霞鹜文楷、JetBrainsMono NFM、
HarmonyOS Sans SC（Libertinus Serif 与 New Computer Modern Math 由 Typst 自带）。这些字体都可以免费下载，
`scripts/fetch-fonts.sh` 会按固定的版本下载到 `build/fonts` 并校验哈希。编译时只用这个目录里的字体，不读系统字体，
所以排出的版面与 Actions 上的完全相同。主题用到 Typst Universe 上的 `cjk-unbreak` 包，配图用到 `cetz` 包（0.4.2），
第一次编译时需要联网，Typst 会自动下载并缓存。在仓库根目录执行：

```
bash scripts/fetch-fonts.sh
typst compile --root . --font-path build/fonts --ignore-system-fonts book/main.typ build/book.pdf
```

## 测试

书中的每段代码都来自 `code/` 下的真实文件，并由 `tests/` 中的程序与暴力解法对拍：

```
python tests/run.py
```

需要 `g++`（支持 C++20，GCC 10 及以上）。

## 目录结构

```
book/main.typ          全书入口
book/theme/            排版主题与代码配色
book/chapters/         各章正文
code/                  书中收录的代码（按章分目录）
problems/              真题章节的题目，每题一个文件夹，可随时增删（见其中的 README）
tests/                 代码测试
docs/写作规范.md        内容、排版、代码与测试的约定
```

## 许可证

- 代码以 MIT 许可证发布，见 `LICENSE`。这包括 `code/`、`tests/`、`problems/` 中的 `.cpp` 文件，以及其余脚本。
- 书的正文、配图和题目讲解以 CC BY 4.0 发布，见 `LICENSE-CC-BY-4.0`。这包括 `book/` 和 `problems/` 中的 `.typ` 文件。
  转载或改编时请注明出自本书。
- `book/theme/PowerShell.sublime-syntax` 取自 SublimeText/PowerShell 仓库，沿用它自己的 MIT 许可证，见文件开头。
