#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: 0.8pt + ink)
  let p = ((.95,3.68),(.95,2.28),(3.45,2.28),(.95,1.31),(.95,.34),(3.45,1.31))
  for (a,b) in ((0,1),(1,3),(3,4),(2,5)) { line(p.at(a),p.at(b),stroke: 1.65pt) }
  line(p.at(0),p.at(2),stroke:(thickness:.85pt,dash:"dashed"))
  for (i,pos) in p.enumerate() {
    circle(pos, radius: .23, fill: if i in (4,5) {gray-fill-strong} else {white}, stroke: .75pt)
    content(pos, text(weight:"bold",str(i)))
  }
  content((1.38,3.68),[链顶],anchor:"west"); content((3.86,2.28),[链顶],anchor:"west")
  line((1.82,.56),(2.42,.56),stroke:1.65pt); content((2.58,.56),[重边],anchor:"west")
  line((1.82,.14),(2.42,.14),stroke:(thickness:.85pt,dash:"dashed")); content((2.58,.14),[轻边],anchor:"west")
  line((4.86,.06),(4.86,3.97),stroke:.4pt+gray-rule)
  content((5.22,3.68),[*点在数组里的位置*],anchor:"west")
  content((5.22,2.62),[位置],anchor:"west"); content((5.22,2.03),[点号],anchor:"west")
  // 两段仍按浅到深存储；箭头另画在格子外，独立表示读取方向。
  let xs = (6.90,7.91,8.92,9.93,11.22,12.23)
  for (i,u) in (0,1,3,4,2,5).enumerate() {
    let x = xs.at(i)
    rect((x - .505,1.76),(x + .505,2.30),stroke:.6pt,fill:if i < 4 {gray-fill} else {white})
    content((x,2.62),text(size:size-small,str(i))); content((x,2.03),text(weight:"bold",str(u)))
  }
  line((9.93,1.49),(6.90,1.49),mark:(end:">"),stroke:1pt)
  line((11.22,1.49),(12.23,1.49),mark:(end:">"),stroke:1pt)
  content((8.4,1.05),[先逆读 $[0,3]$]); content((11.72,1.05),[再顺读 $[4,5]$])
  content((5.22,.24),[经过的点：$4 arrow.r 3 arrow.r 1 arrow.r 0 arrow.r 2 arrow.r 5$],anchor:"west")
})
