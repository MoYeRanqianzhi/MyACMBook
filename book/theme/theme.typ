// 全书排版主题。
//
// 设计原则：
// - 简约的衬线书籍风格：标题与正文都用思源宋体（标题用 Bold），西文与数字用 Libertinus，章首与页眉用霞鹜文楷。
// - 正文全黑，只有代码块彩色高亮；提示框、表格、页眉都只用黑与灰，黑白打印不丢信息。
// - 双面印刷：页边距内宽外窄（装订侧在内），页码、页眉、章节拇指索引都放在外侧，方便赛场快速翻找。
// - 代码从 /code 下的真实 .cpp 文件读入（`code-file`），书中的代码与测试编译的代码是同一份文件。
//
// 编译：先执行 `bash scripts/fetch-fonts.sh` 下载字体，再在仓库根目录执行
// `typst compile --root . --font-path build/fonts --ignore-system-fonts book/main.typ`。

// 源码里两个汉字之间换行时，Typst 0.13 会在两字之间留下一个空格（Typst 的已知问题）。
// cjk-unbreak（MIT 许可，Typst Universe 包，首次编译时自动下载）去掉这类空格，
// 汉字与西文之间的空格和代码块里的内容都保持不变。
#import "@preview/cjk-unbreak:0.2.3": remove-cjk-break-space

// ---------- 字体与颜色 ----------

// 这里只列能公开下载的字体，scripts/fetch-fonts.sh 会把它们下载到 build/fonts。
// CI 编译时加 --ignore-system-fonts，只用这个目录里的字体，所以任何机器上排出的版面都一样；
// 如果这里写了一个下载脚本里没有的字体，CI 会报 unknown font family，而不是悄悄换成别的字体。
//
// 字体列表按顺序回退：西文字形先取 Libertinus，中文字形再落到后面的中文字体。
#let font-serif = ("Libertinus Serif", "Source Han Serif")
//
// 标题、提示框的标签、表头和目录用思源宋体的 Bold（字重 700）：正文是 Medium，加粗是 Heavy，
// 标题的粗细夹在两者之间，既醒目又不会和加粗的正文混淆。标题里的西文同样取 Libertinus 的 Bold，与中文粗细相配。
// 所有 font-display 的地方都要同时写 weight: weight-display，否则会按正文的字重取到 Medium。
#let font-display = ("Libertinus Serif", "Source Han Serif")
#let weight-display = 700
// 章首「第几章」和页眉用楷体，与宋体正文区分。霞鹜文楷要写它的中文族名：
// Typst 只按字体文件里的这一个族名匹配，写 "LXGW WenKai" 会报 unknown font family。
#let font-kai = ("Libertinus Serif", "霞鶩文楷")
#let font-mono = ("JetBrainsMono NFM", "HarmonyOS Sans SC")
// 公式里的中文（如 $[1, "总个数"]$）落到思源宋体。数学字体没有汉字；
// 不列出中文字体时，Typst 会从系统里随便找一个有这些字形的字体，各台机器排出的字形就不一样。
#let font-math = ("New Computer Modern Math", "Source Han Serif")

#let ink = rgb("#111111")
#let gray-text = rgb("#5A5A5A")
#let gray-light = rgb("#B4B4B4")
#let gray-rule = rgb("#BFC3C8")
#let gray-fill = rgb("#F5F5F3")
#let gray-fill-strong = rgb("#EAEAE6")
#let lineno-color = rgb("#A0A0A0")

#let size-body = 10pt
#let size-code = 8.4pt
#let size-small = 8.6pt

// 章节数，用于把拇指索引在外侧边缘上均匀排开；增删章节时同步修改。
#let tab-count = 20

// ---------- 章节辅助 ----------

// 当前页所属的一级标题（章）。章首页返回该章本身。
#let current-chapter() = {
  let here-page = here().page()
  let starts = query(heading.where(level: 1)).filter(h => h.location().page() <= here-page)
  if starts.len() == 0 { none } else { starts.last() }
}

// 页眉显示的节：本页页首正处在哪一节，就显示哪一节。
// 取本页之前开始的最后一节；若某节正好从本页最上方开始，也算作页首所在的节。
// 本页之前没有任何节时（章首页之后的第一页等），取本页开始的第一节。
#let current-section() = {
  let here-page = here().page()
  let chapter = current-chapter()
  if chapter == none { return none }
  let secs = query(heading.where(level: 2)).filter(h => {
    let p = h.location().page()
    p <= here-page and p >= chapter.location().page()
  })
  if secs.len() == 0 { return none }
  let at-top(h) = {
    let pos = h.location().position()
    pos.page < here-page or pos.y < 40mm
  }
  let started = secs.filter(at-top)
  if started.len() > 0 { started.last() } else { secs.first() }
}

#let is-chapter-start() = {
  let here-page = here().page()
  query(heading.where(level: 1)).any(h => h.location().page() == here-page)
}

// 外侧边缘的章节拇指索引：黑底白字，按章号自上而下排列。
// 合上书时从侧面能看到一列黑色色块，按位置直接翻到对应章。
#let thumb-tab() = context {
  let chapter = current-chapter()
  if chapter == none or chapter.numbering == none { return }
  let idx = counter(heading).at(chapter.location()).first()
  let odd = calc.odd(here().page())
  let margin-y = 24mm
  let h = (297mm - 2 * margin-y) / tab-count
  let tab = box(
    width: 8mm,
    height: h - 1.6mm,
    fill: ink,
    radius: if odd { (left: 1.2mm) } else { (right: 1.2mm) },
    align(center + horizon, text(font: font-serif, size: 9.5pt, fill: white, str(idx))),
  )
  let dy = margin-y + (idx - 1) * h
  if odd { place(top + right, dy: dy, tab) } else { place(top + left, dy: dy, tab) }
}

// ---------- 代码块 ----------

// 带行号的代码块。
// prefix：作者 VSCode 模板的补全前缀，显示为左上角黑底白字的等宽标签，与编辑器里输入的前缀一致；
// title：模板名称或文件名，紧跟在标签之后；note：右上角的补充说明，通常是复杂度。
#let code-block(it, prefix: none, title: none, note: none) = {
  let lines = it.lines
  let header = if prefix != none or title != none or note != none {
    block(
      width: 100%,
      inset: (x: 7pt, top: 4.5pt, bottom: 4pt),
      below: 0pt,
      // 标题栏与下面的代码粘在一起，不会单独留在页底。
      sticky: true,
      stroke: (bottom: 0.4pt + gray-rule),
      text(size: 8.6pt, fill: ink)[
        #if prefix != none {
          box(
            fill: ink,
            inset: (x: 3.2pt, y: 1.3pt),
            outset: (y: 0.6pt),
            radius: 1pt,
            text(font: font-mono, size: 7.6pt, weight: "bold", fill: white, ligatures: false, prefix),
          )
          h(6pt)
        }
        #if title != none { text(font: font-display, weight: weight-display, title) }
        #h(1fr)
        #if note != none { text(fill: gray-text, size: 8pt, note) }
      ],
    )
  }
  block(
    width: 100%,
    stroke: 0.5pt + gray-rule,
    radius: 2pt,
    clip: true,
    breakable: true,
    fill: gray-fill,
    above: 1em,
    below: 1em,
    {
      header
      block(
        width: 100%,
        inset: (x: 6pt, y: 5pt),
        above: 0pt,
        // 只有一行时不标行号：单条命令前的「1」没有信息，反而容易被当成命令的一部分抄进去。
        if lines.len() == 1 {
          par(hanging-indent: 2em, lines.first().body)
        } else {
          grid(
            columns: (auto, 1fr),
            column-gutter: 8pt,
            row-gutter: 0.42em,
            ..lines
              .map(l => (
                align(right, text(fill: lineno-color, size: size-code - 1pt, str(l.number))),
                // 超长行折行时缩进，避免与下一行代码混淆。
                par(hanging-indent: 2em, l.body),
              ))
              .flatten()
          )
        },
      )
    },
  )
}

// 从 /code 读入 C++ 文件并排版。path 以仓库根为起点，例如 "/code/ds/bit.cpp"。
// 来自作者模板的代码传 prefix（如 "bit"）；title 省略时显示文件名。
#let code-file(path, prefix: none, title: auto, note: none, lang: "cpp") = {
  let src = read(path).trim(at: end)
  let name = if title == auto { path.split("/").last() } else { title }
  // raw 的 lines 字段只在 show 规则里可用，所以借一个局部 show 规则把标题传进去。
  show raw.where(block: true): it => code-block(it, prefix: prefix, title: name, note: note)
  raw(src, lang: lang, block: true)
}

// 给手写的代码块加标题栏：#titled-code[Linux Bash：编译运行][```bash ...```]。
// 终端命令每块只放一条，标题写明终端和用途，抄的时候不用再分辨第几行是哪条。
#let titled-code(title, body) = {
  show raw.where(block: true): it => code-block(it, title: title)
  body
}

// ---------- 提示框 ----------

// 统一的侧栏提示框：左侧竖线 + 小标宋标签。黑白打印下靠线宽、底色与标签样式区分类型。
#let callout(label, body, bar: 0.8pt, strong-tag: false) = block(
  width: 100%,
  inset: (left: 10pt, right: 6pt, y: 5.5pt),
  stroke: (left: bar + ink),
  fill: if strong-tag { gray-fill } else { none },
  above: 1em,
  below: 1em,
  breakable: true,
  {
    let tag = if strong-tag {
      box(
        fill: ink,
        inset: (x: 3.5pt, y: 1.6pt),
        outset: (y: 0.4pt),
        radius: 1pt,
        text(font: font-display, weight: weight-display, size: size-small, fill: white, label),
      )
    } else {
      text(font: font-display, weight: weight-display, size: size-small + 0.4pt, label)
    }
    tag
    h(0.7em)
    body
  },
)

#let tip(body) = callout("提示", body)
#let warn(body) = callout("易错", body, bar: 1.8pt, strong-tag: true)
#let usage(body) = callout("用法", body)
#let idea(body) = callout("思路", body)

// ---------- 真题 ----------

// 真题的题目信息：来源、难度和知识点各占一格，放在题目标题下面，翻到这一页先看它决定读不读。
// level 用「签到 / 简单 / 中等 / 较难 / 困难」五档之一，limits 写时间和内存限制。
#let problem-info(source: none, level: none, tags: none, limits: none) = block(
  width: 100%,
  above: 0.8em,
  below: 1em,
  inset: (y: 3.5pt),
  stroke: (top: 0.45pt + ink, bottom: 0.45pt + ink),
  {
    set text(size: size-small)
    set par(justify: false)
    let item(label, body) = if body != none {
      box[#text(font: font-display, weight: weight-display, label)#h(0.5em)#body]
    }
    let items = (
      item("来源", source),
      item("难度", level),
      item("限制", limits),
      item("知识点", tags),
    ).filter(x => x != none)
    items.join(h(1.6em))
  },
)

// 题面：原文是英文时，先用 lang: "en" 放原文，再用默认的中文放译文，两段分开排，
// 英文按英文规则断词和对齐。label 是左上角的标签，例如「原文」「译文」「题面」。
#let statement(body, label: "题面", lang: "zh") = block(
  width: 100%,
  inset: (x: 8pt, y: 6pt),
  stroke: 0.5pt + gray-rule,
  radius: 2pt,
  above: 1em,
  below: 1em,
  breakable: true,
  {
    text(font: font-display, weight: weight-display, size: size-small + 0.4pt, label)
    v(0.2em)
    if lang == "en" {
      set text(lang: "en", region: none)
      set par(justify: true)
      body
    } else {
      body
    }
  },
)

// 配图：body 是一张 cetz 画布（见 book/figures/），整体居中、不跨页；caption 是图下一行说明。
// 全书黑白打印，图里只用黑线、灰度填充、线型和文字标注区分不同的东西，不靠颜色。
#let diagram(body, caption: none) = block(
  width: 100%,
  above: 1em,
  below: 1em,
  breakable: false,
  {
    set align(center)
    set text(size: size-small)
    body
    if caption != none {
      v(0.4em)
      text(fill: gray-text, caption)
    }
  },
)

// 复杂度标记：正文里写 #cx[$O(n log n)$]。
#let cx(body) = box(
  stroke: 0.45pt + gray-text,
  inset: (x: 3pt, y: 1.5pt),
  outset: (y: 1pt),
  radius: 1.5pt,
  text(size: 8.6pt, body),
)

// ---------- 表格 ----------

// 三线表。header 为表头数组，其余为单元格。用于函数手册、复杂度对照等。
#let ftable(columns: auto, header: (), ..cells) = table(
  columns: columns,
  stroke: none,
  inset: (x: 5pt, y: 4.2pt),
  align: left + horizon,
  table.hline(stroke: 0.9pt + ink),
  table.header(..header.map(h => text(font: font-display, weight: weight-display, size: size-small + 0.4pt, h))),
  table.hline(stroke: 0.45pt + ink),
  ..cells,
  table.hline(stroke: 0.9pt + ink),
)

// ---------- 章首 ----------

// 章首页：右上角大号章序数字，「第某章」字样，小标宋章名，细短线，再列出本章各节及页码。
#let chapter-opener(it) = {
  pagebreak(weak: true)
  let loc = it.location()
  let numbered = it.numbering != none
  v(4mm)
  if numbered {
    let n = counter(heading).at(loc).first()
    grid(
      columns: (1fr, auto),
      align: (left + bottom, right + bottom),
      text(font: font-kai, size: 12pt, fill: gray-text, tracking: 0.25em)[第#numbering("一", n)章],
      text(font: font-serif, size: 64pt, fill: gray-light, str(n)),
    )
    v(1mm)
  }
  block(below: 4mm, text(font: font-display, weight: weight-display, size: 26pt, tracking: 0.04em, it.body))
  line(length: 28mm, stroke: 0.9pt + ink)
  v(5mm)
  // 本章小节目录：翻到章首即可按页码定位，不必回到书前的总目录。
  // Typst 的分栏不会自动平衡，先排满左栏再排右栏，所以这里手工把条目对半分成两栏：
  // 左栏取前 ceil(n / 2) 条，右栏取其余；两栏各自独立排列，一栏里的长标题折行不会撑开另一栏的行距。
  context {
    let nexts = query(heading.where(level: 1).after(loc)).filter(h => h.location() != loc)
    let sel = selector(heading.where(level: 2)).after(loc)
    if nexts.len() > 0 { sel = sel.before(nexts.first().location()) }
    let secs = query(sel)
    if secs.len() == 0 { return }
    // 一条目录：编号、标题与点线、页码。标题过长时在本栏内折行，点线与页码对齐到最后一行。
    let entry(h) = {
      let hl = h.location()
      let num = numbering("1.1", ..counter(heading).at(hl))
      let pg = counter(page).at(hl).first()
      link(hl, grid(
        columns: (2.6em, 1fr, 1.6em),
        align: (left + top, left + bottom, right + bottom),
        text(fill: gray-text, num),
        [#h.body#box(width: 1fr, inset: (left: 3pt, right: 2pt), repeat(text(fill: gray-light)[.], gap: 2pt))],
        str(pg),
      ))
    }
    let half = calc.ceil(secs.len() / 2)
    let column(hs) = stack(spacing: 0.75em, ..hs.map(entry))
    set text(size: 9pt)
    set par(justify: false)
    block(
      width: 100%,
      inset: (y: 3.2mm),
      stroke: (top: 0.4pt + gray-rule, bottom: 0.4pt + gray-rule),
      grid(columns: (1fr, 1fr), column-gutter: 10mm, column(secs.slice(0, half)), column(secs.slice(half))),
    )
  }
  v(6mm)
}

// ---------- 全书设置 ----------

#let book(title: "", body) = {
  set document(title: title)
  set text(font: font-serif, size: size-body, fill: ink, lang: "zh", region: "cn")
  set par(justify: true, leading: 0.85em, spacing: 1.15em, first-line-indent: 0em)
  show math.equation: set text(font: font-math)
  // 源码里在中文标点后换行时，Typst 会留下一个空格，渲染成「。 下一句」。去掉这类空格。
  show regex("[。，、；：！？）」』]\s+"): it => it.text.trim()
  // 「C++11」「g++」之类的名字不能从 + 号处断行，否则读成「C+」和「+11」。
  // 末尾的 word joiner 让紧跟的「；」「：」不会因为盒子而落到下一行行首。
  show regex("[A-Za-z]\+\+[0-9a-z]*"): it => { box(it); sym.wj }
  show: remove-cjk-break-space
  // 中文粗体用思源宋体 Heavy；本机思源宋体只有 250 / 500 / 900 三个字重。
  show strong: set text(weight: 900)

  set page(
    paper: "a4",
    margin: (inside: 22mm, outside: 18mm, top: 21mm, bottom: 19mm),
    header: context {
      if is-chapter-start() { return }
      let chapter = current-chapter()
      if chapter == none { return }
      let section = current-section()
      let odd = calc.odd(here().page())
      set text(font: font-kai, size: 8.8pt, fill: gray-text)
      let num = if chapter.numbering != none { counter(heading).at(chapter.location()).first() }
      let chap = [#if num != none [第#numbering("一", num)章#h(0.8em)]#chapter.body]
      let sec = if section != none { section.body }
      set block(spacing: 0pt)
      if odd { grid(columns: (1fr, auto), sec, chap) } else { grid(columns: (auto, 1fr), chap, align(right, sec)) }
      v(3.5pt)
      line(length: 100%, stroke: 0.35pt + gray-rule)
    },
    footer: context {
      let n = text(font: font-serif, size: 9pt, counter(page).display())
      if calc.odd(here().page()) { align(right, n) } else { align(left, n) }
    },
    background: thumb-tab(),
  )

  // 标题：小标宋，编号用 Libertinus 数字并略淡。
  set heading(numbering: "1.1.1")
  show heading: set text(font: font-display, weight: weight-display)
  show heading.where(level: 1): chapter-opener
  show heading.where(level: 2): it => {
    v(5mm, weak: true)
    block(sticky: true, below: 3.2mm, text(size: 14pt)[
      #if it.numbering != none {
        text(font: font-serif, fill: gray-text, counter(heading).display())
        h(0.7em)
      }#it.body
    ])
  }
  show heading.where(level: 3): it => {
    v(3mm, weak: true)
    block(sticky: true, below: 2.4mm, text(size: 11.2pt)[
      #if it.numbering != none {
        text(font: font-serif, fill: gray-text, counter(heading).display())
        h(0.6em)
      }#it.body
    ])
  }
  show heading.where(level: 4): it => block(sticky: true, above: 1.2em, below: 0.7em, text(size: 10.2pt, it.body))

  // 代码：块级代码统一走 code-block；行内代码浅灰底。
  set raw(theme: "print-light.tmTheme", tab-size: 4)
  // Typst 0.13 内置语法缺 PowerShell，补上这一种（加入默认语法集，不替换其他语言）。
  set raw(syntaxes: "PowerShell.sublime-syntax")
  // 关闭连字：`<=`、`==`、`!=` 等必须按原样显示，抄写时不能有歧义。
  show raw: set text(font: font-mono, size: size-code, ligatures: false, features: (calt: 0))
  show raw.where(block: true): it => code-block(it)
  // 行内代码：整段不可断开会把前一行的字距拉开，在连字符处断开又会让 `-Wl,--stack` 之类的参数抄错，
  // 所以只允许在空格处断行：按空格切成若干不可断开的小段，再整体加浅灰底。
  // 末尾加一个 word joiner（U+2060）：小段是盒子，按 Unicode 断行规则，盒子与紧跟的「；」「：」之间
  // 可以断开，会让它们落到下一行行首。「（」后、「、」「。」「）」前本来就不断行，所以开头不加，
  // 否则「`a`、`b`」连写时「、」两侧都不能断，只能从代码中间的空格断开。
  // 底色分段画：每个小段自带圆角底色，向两侧各多出 1.2pt；段间的空格单独画一块不外扩的直角底色。
  // 不能整体套一层 highlight：那样空格也会外扩 1.2pt，而空格的底色画在前一段之后，
  // 会盖住前一段最后一个字符的右边缘（空格前的字母被削掉一块）。
  show raw.where(block: false): it => {
    let shade(body, extent, radius) = highlight(
      fill: gray-fill-strong,
      extent: extent,
      top-edge: 0.82em,
      bottom-edge: -0.24em,
      radius: radius,
      body,
    )
    text(
      font: font-mono,
      size: 8.8pt,
      ligatures: false,
      features: (calt: 0),
      it.text.split(" ").map(w => box(shade(w, 1.2pt, 1.5pt))).join(shade(" ", 0pt, 0pt)),
    )
    sym.wj
  }

  // 列表与表格
  set list(indent: 0.6em, body-indent: 0.55em, marker: (text(size: 0.8em)[■], [–]))
  set enum(indent: 0.6em, body-indent: 0.55em)
  show table: set text(size: 9pt)
  show table: set par(justify: false, leading: 0.7em)

  // 全书目录
  show outline.entry.where(level: 1): it => {
    v(1.1em, weak: true)
    link(it.element.location(), text(font: font-display, weight: weight-display, size: 11pt)[
      #box(width: 2.2em, text(font: font-serif, it.prefix()))#it.body()#h(1fr)#text(font: font-serif, it.page())
    ])
  }
  set outline(indent: auto)

  body
}

// 封面：居中、留白、细线，不用彩色。title 为西文书名，name 为其下的中文书名，subtitle 为细线下的一行说明。
#let cover(title: "", name: "", subtitle: "") = page(
  header: none,
  footer: none,
  background: none,
  margin: (x: 25mm, y: 30mm),
  align(center, {
    v(1fr)
    text(font: font-serif, size: 44pt, tracking: 0.02em, title)
    v(5mm)
    text(font: font-display, weight: weight-display, size: 20pt, tracking: 0.2em, name)
    v(12mm)
    line(length: 45%, stroke: 0.5pt + ink)
    v(6mm)
    text(font: font-kai, size: 12pt, fill: gray-text, subtitle)
    v(2fr)
  }),
)
