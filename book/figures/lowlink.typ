#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 9mm, {
  import cetz.draw: *
  set-style(stroke: 0.8pt + ink)
  let xs = (1.2, 5.4, 9.6)
  line((1.2,2.3),(5.4,2.3))
  bezier((1.2,2.3),(5.4,2.3),(1.9,4.15),(4.7,4.15),
    stroke: (dash: "dashed", thickness: .9pt))
  line((5.4,2.3),(9.6,2.3),stroke: 2pt)
  content((3.3,4.07),[边 1：返祖边]); content((3.3,1.97),[边 0])
  content((7.5,2.68),[边 2：桥])
  for (i,x) in xs.enumerate() {
    // 先画白底的外圈，挡住伸进两圈之间的边，再画里圈。
    if i == 1 {circle((x,2.3),radius: .36,fill: white)}
    circle((x,2.3),radius: .28,fill: if i == 1 {gray-fill-strong} else {white})
    content((x,2.3),text(weight: "bold",str(i)))
    content((x,1.34),([1 / 1],[2 / 1],[3 / 3]).at(i))
  }
  content((1.2,.68),[各点下方：$"tin" "/" "low"$]); content((5.4,.68),[割点])
  content((3.3,.08),[$"low"[1] = "tin"[0]$]); content((7.5,.08),[$"low"[2] > "tin"[1]$])
})
