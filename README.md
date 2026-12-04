# MyACMBook（墨叶比赛用书）

一本为 ICPC / CCPC 比赛现场设计的打印版速查手册：开头是比赛模板、C++ 语法速查与 STL / 库函数手册，
后面按由浅入深的顺序收录各类算法模板与解题技巧。正文黑色、代码彩色高亮，黑白打印也能分辨。

## 构建

需要 [Typst](https://typst.app) 0.13 及书中用到的字体（Libertinus Serif、思源宋体 Source Han Serif、
方正小标宋 FZXiaoBiaoSong-B05S、华文楷体 STKaiti 或楷体 KaiTi、HarmonyOS Sans SC、JetBrainsMono NFM、
New Computer Modern Math）。主题用到 Typst Universe 上的 `cjk-unbreak` 包，配图用到 `cetz` 包（0.4.2），第一次编译时需要联网，
Typst 会自动下载并缓存。在仓库根目录执行：

```
typst compile --root . book/main.typ build/book.pdf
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
