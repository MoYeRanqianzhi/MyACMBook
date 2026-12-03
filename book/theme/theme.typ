// 全书排版主题。
//
// 设计原则：
// - 正文全黑，只有代码块彩色高亮；所有提示框、表格、页眉都只用黑与灰，黑白打印不丢信息。
// - 双面印刷：页边距内宽外窄（装订侧在内），页码、页眉、章节拇指索引都放在外侧，方便赛场快速翻找。
// - 代码从 /code 下的真实 .cpp 文件读入（`code-file`），书中的代码与测试编译的代码是同一份文件。
//
// 编译：在仓库根目录执行 `typst compile --root . book/main.typ`。

// ---------- 字体与颜色 ----------

#let font-serif = ("Libertinus Serif", "Source Han Serif")
#let font-sans = ("HarmonyOS Sans SC",)
#let font-mono = ("JetBrainsMono NFM", "HarmonyOS Sans SC")
#let font-math = ("New Computer Modern Math",)

#let ink = rgb("#111111")
#let gray-text = rgb("#555555")
#let gray-rule = rgb("#B8BCC2")
#let gray-fill = rgb("#F4F5F7")
#let gray-fill-strong = rgb("#E6E8EC")
#let lineno-color = rgb("#9AA0A6")

#let size-body = 10pt
#let size-code = 8.4pt
#let size-small = 8.5pt

// 章节数，用于把拇指索引在外侧边缘上均匀排开；增删章节时同步修改。
#let tab-count = 18

// ---------- 章节辅助 ----------

// 当前页所属的一级标题（章）。章首页返回该章本身。
#let current-chapter() = {
  let here-page = here().page()
  let starts = query(heading.where(level: 1)).filter(h => h.location().page() <= here-page)
  if starts.len() == 0 { none } else { starts.last() }
}

// 当前页最近的二级标题（节），用于页眉。
#let current-section() = {
  let here-page = here().page()
  let chapter = current-chapter()
  if chapter == none { return none }
  let secs = query(heading.where(level: 2)).filter(h => {
    let p = h.location().page()
    p <= here-page and h.location().position().y >= 0pt and p >= chapter.location().page()
  })
  if secs.len() == 0 { none } else { secs.last() }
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
  let margin-y = 22mm
  let avail = 297mm - 2 * margin-y
  let h = avail / tab-count
  let w = 9mm
  let dy = margin-y + (idx - 1) * h
  let tab = box(
    width: w,
    height: h - 1.2mm,
    fill: ink,
    radius: if odd { (left: 1.6mm) } else { (right: 1.6mm) },
    align(center + horizon, text(font: font-sans, size: 9pt, weight: "bold", fill: white, str(idx))),
  )
  if odd {
    place(top + right, dx: 0mm, dy: dy, tab)
  } else {
    place(top + left, dx: 0mm, dy: dy, tab)
  }
}

// ---------- 代码块 ----------

// 带行号的代码块。title 显示在左上角（通常是文件名或模板前缀），note 显示在右上角（通常是复杂度）。
#let code-block(it, title: none, note: none) = {
  let lines = it.lines
  let digits = str(lines.len()).len()
  let header = if title != none or note != none {
    block(
      width: 100%,
      fill: gray-fill-strong,
      inset: (x: 7pt, y: 3.6pt),
      below: 0pt,
      text(font: font-sans, size: 7.8pt, fill: ink)[
        #if title != none { strong(title) }
        #h(1fr)
        #if note != none { text(fill: gray-text, note) }
      ],
    )
  }
  block(
    width: 100%,
    stroke: 0.6pt + gray-rule,
    radius: 2.5pt,
    clip: true,
    breakable: true,
    above: 0.9em,
    below: 0.9em,
    {
      header
      block(
        width: 100%,
        fill: gray-fill,
        inset: (x: 6pt, y: 5pt),
        above: 0pt,
        grid(
          columns: (auto, 1fr),
          column-gutter: 7pt,
          row-gutter: 0.42em,
          ..lines
            .map(l => (
              align(right, text(fill: lineno-color, size: size-code - 1pt, str(l.number))),
              par(hanging-indent: 2em, l.body),
            ))
            .flatten()
        ),
      )
    },
  )
}

// 从 /code 读入 C++ 文件并排版。path 以仓库根为起点，例如 "/code/ds/bit.cpp"。
#let code-file(path, title: auto, note: none, lang: "cpp") = {
  let src = read(path).trim(at: end)
  let name = if title == auto { path.split("/").last() } else { title }
  // raw 的 lines 字段只在 show 规则里可用，所以借一个局部 show 规则把标题传进去。
  show raw.where(block: true): it => code-block(it, title: name, note: note)
  raw(src, lang: lang, block: true)
}

// ---------- 提示框 ----------

// 统一的侧栏提示框：左侧粗竖线 + 标签。黑白打印下靠线宽与标签样式区分类型。
#let callout(label, body, bar: 1.2pt, tag-inverse: false) = block(
  width: 100%,
  inset: (left: 9pt, right: 6pt, y: 5pt),
  stroke: (left: bar + ink),
  fill: if tag-inverse { gray-fill } else { none },
  above: 0.9em,
  below: 0.9em,
  breakable: true,
  {
    let tag = if tag-inverse {
      box(fill: ink, inset: (x: 3pt, y: 1.5pt), radius: 1pt, text(fill: white, weight: "bold", label))
    } else {
      text(weight: "bold", label)
    }
    text(font: font-sans, size: size-small, tag)
    h(0.6em)
    body
  },
)

#let tip(body) = callout("提示", body)
#let warn(body) = callout("易错", body, bar: 2.4pt, tag-inverse: true)
#let usage(body) = callout("用法", body)
#let idea(body) = callout("思路", body)

// 复杂度标记：正文里写 #cx[$O(n log n)$]。
#let cx(body) = box(
  stroke: 0.5pt + gray-rule,
  inset: (x: 3pt, y: 1.5pt),
  outset: (y: 1pt),
  radius: 1.5pt,
  text(font: font-sans, size: 8pt, body),
)

// ---------- 表格 ----------

// 三线表。header 为表头数组，其余为单元格。用于函数手册、复杂度对照等。
#let ftable(columns: auto, header: (), ..cells) = {
  let n = if type(columns) == array { columns.len() } else { header.len() }
  table(
    columns: columns,
    stroke: none,
    inset: (x: 5pt, y: 4pt),
    align: left + horizon,
    table.hline(stroke: 1pt + ink),
    table.header(..header.map(h => text(font: font-sans, weight: "bold", size: size-small, h))),
    table.hline(stroke: 0.5pt + ink),
    ..cells,
    table.hline(stroke: 1pt + ink),
  )
}

// ---------- 全书设置 ----------

#let book(title: "", subtitle: "", body) = {
  set document(title: title)
  set text(font: font-serif, size: size-body, fill: ink, lang: "zh", region: "cn")
  set par(justify: true, leading: 0.78em, spacing: 1.1em, first-line-indent: 0em)
  show math.equation: set text(font: font-math)

  set page(
    paper: "a4",
    margin: (inside: 22mm, outside: 17mm, top: 20mm, bottom: 18mm),
    header: context {
      if is-chapter-start() { return }
      let chapter = current-chapter()
      if chapter == none { return }
      let section = current-section()
      let odd = calc.odd(here().page())
      let num = if chapter.numbering != none { counter(heading).at(chapter.location()).first() }
      let left-part = text(font: font-sans, size: 8pt, fill: gray-text)[
        #if num != none [第 #num 章 #h(0.4em)]#chapter.body
      ]
      let right-part = if section != none {
        text(font: font-sans, size: 8pt, fill: gray-text, section.body)
      }
      set block(spacing: 0pt)
      if odd {
        grid(columns: (1fr, auto), right-part, left-part)
      } else {
        grid(columns: (auto, 1fr), left-part, align(right, right-part))
      }
      v(3pt)
      line(length: 100%, stroke: 0.4pt + gray-rule)
    },
    footer: context {
      let odd = calc.odd(here().page())
      let n = text(font: font-sans, size: 8.5pt, counter(page).display())
      if odd { align(right, n) } else { align(left, n) }
    },
    background: thumb-tab(),
  )

  // 标题
  set heading(numbering: "1.1.1")
  show heading: set text(font: font-sans, weight: "bold")
  show heading.where(level: 1): it => {
    pagebreak(weak: true)
    v(6mm)
    if it.numbering != none {
      text(size: 10pt, fill: gray-text, weight: "regular")[第 #counter(heading).display("1") 章]
      v(-1mm)
    }
    block(text(size: 22pt, it.body), below: 3mm)
    line(length: 100%, stroke: 1.2pt + ink)
    v(5mm)
  }
  show heading.where(level: 2): it => {
    v(4mm, weak: true)
    block(sticky: true, below: 3mm, text(size: 13.5pt)[
      #if it.numbering != none [#counter(heading).display() #h(0.5em)]#it.body
    ])
  }
  show heading.where(level: 3): it => {
    v(2.5mm, weak: true)
    block(sticky: true, below: 2.2mm, text(size: 11pt)[
      #if it.numbering != none [#counter(heading).display() #h(0.4em)]#it.body
    ])
  }
  show heading.where(level: 4): it => block(sticky: true, above: 1.1em, below: 0.7em, text(size: 10pt, it.body))

  // 代码：块级代码统一走 code-block；行内代码浅灰底。
  set raw(theme: "print-light.tmTheme", tab-size: 4)
  // 关闭连字：`<=`、`==`、`!=` 等必须按原样显示，抄写时不能有歧义。
  show raw: set text(font: font-mono, size: size-code, ligatures: false, features: (calt: 0))
  show raw.where(block: true): it => code-block(it)
  show raw.where(block: false): it => box(
    fill: gray-fill,
    inset: (x: 2pt),
    outset: (y: 2pt),
    radius: 1.5pt,
    text(size: 9pt, it),
  )

  // 列表与表格
  set list(indent: 0.6em, body-indent: 0.5em, marker: ([•], [◦]))
  set enum(indent: 0.6em, body-indent: 0.5em)
  show table: set text(size: 9pt)
  show table: set par(justify: false)

  // 目录
  show outline.entry.where(level: 1): it => {
    v(0.7em, weak: true)
    text(font: font-sans, weight: "bold", it)
  }
  set outline(indent: auto)

  body
}

// 封面：简洁的大标题，不占用彩色。
#let cover(title: "", subtitle: "", note: "") = page(header: none, footer: none, background: none, {
  v(1fr)
  line(length: 100%, stroke: 2pt + ink)
  v(6mm)
  text(font: font-sans, size: 30pt, weight: "bold", title)
  v(3mm)
  text(font: font-sans, size: 13pt, fill: gray-text, subtitle)
  v(6mm)
  line(length: 100%, stroke: 0.6pt + ink)
  v(2fr)
  text(font: font-sans, size: 9pt, fill: gray-text, note)
})
