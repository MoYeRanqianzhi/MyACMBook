#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: 0.8pt + ink)
  let solid = (thickness: .8pt, paint: ink)
  let bold = (thickness: 1.65pt, paint: ink)
  let arc(a,b,s) = {
    let (x,y) = a; let (u,v) = b
    let d = calc.sqrt((u - x)*(u - x) + (v - y)*(v - y))
    let (dx,dy) = ((u - x)*.27/d,(v - y)*.27/d)
    line((x + dx,y + dy),(u - dx,v - dy),stroke:s,mark:(end:">",fill:ink,stroke:.65pt+ink))
  }
  let node(p,id) = { circle(p,radius:.265,fill:white); content(p,id) }
  let p = ((.3,2),(2,3.05),(2,.95),(4,3.05),(4,.95),(5.7,2))
  for (a,b) in ((0,2),(1,4),(2,3),(4,5)) { arc(p.at(a),p.at(b),solid) }
  for (a,b) in ((0,1),(1,3),(3,5)) { arc(p.at(a),p.at(b),bold) }
  for (i,n) in ([$s$],[A],[B],[X],[Y],[$t$]).enumerate() {node(p.at(i),n)}
  content((3,4.0),[*第一单位流*]); content((3,.16),[每条正向边的容量都是 1])
  line((6.35,0),(6.35,4.2),stroke:.5pt+gray-rule)
  let q = ((7.1,3.05),(9.45,3.05),(11.8,3.05),(11.8,.95),(9.45,.95),(7.1,.95))
  for i in range(5) {
    arc(q.at(i),q.at(i + 1),if i == 2 {(dash:"dashed",thickness:1.15pt)} else {bold})
  }
  for (i,n) in ([$s$],[B],[X],[A],[Y],[$t$]).enumerate() {node(q.at(i),n)}
  content((9.45,4.0),[*第二次增广：只画所走的残量边*])
  content((11.43,2),[撤销 A 到 X],anchor:"east")
  content((9.45,.16),[最终配对：B 与 X，A 与 Y])
})
