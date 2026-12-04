#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: 0.8pt + ink)
  let s = 1.07
  for i in range(4) {
    line((i*s,-.13),(i*s,3.35),stroke:(dash:"dotted",paint:gray-text,thickness:.65pt))
    content((i*s,-.43),str(i)); content((-.42,i*s),str(i))
  }
  rect((s,s),(2*s,2*s),fill:gray-fill-strong,stroke:none)
  rect((0,0),(2*s,2*s),stroke:1pt); rect((s,s),(3*s,3*s),stroke:(thickness:1.1pt,dash:"dashed"))
  content((3.7,-.03),[$x$]); content((-.03,3.74),[$y$])
  let xs = (5.65,8.16,10.75)
  for (i,t) in ([*横向区间*],[*覆盖的纵区间*],[*长度*]).enumerate() {content((xs.at(i),3.22),t)}
  line((4.55,2.86),(11.48,2.86),stroke:.5pt+gray-rule)
  for (i,r) in (([$(0,1)$],[$[0,2]$],[2]), ([$(1,2)$],[$[0,3]$],[3]), ([$(2,3)$],[$[1,3]$],[2])).enumerate() {
    for (j,t) in r.enumerate() {content((xs.at(j),2.27 - i*.72),t)}
  }
  content((8.16,-.22),[面积：$1 times 2 + 1 times 3 + 1 times 2 = 7$])
})
