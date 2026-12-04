#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: .8pt + ink)
  let s=.96
  let at(x,y)=(1.5+x*s,.95+y*s)
  let dot(p)=circle(p,radius:.075,fill:ink)
  line(at(0,0),at(4,0),at(4,2),at(2,4),at(0,2),close:true,stroke:1.15pt + ink)
  for (x,y,t) in ((1,2,[$(1,2)$]),(-1,0,[$(-1,0)$])) {
    line(at(x,y),at(5.4,y),stroke:(dash:"dashed",thickness:.85pt),mark:(end:">"))
    dot(at(x,y)); content((1.5+x*s,.62+y*s),t)
  }
  content((1.75,.55),[$(0,0)$]); content((5.4,.55),[$(4,0)$])
  content((.88,3.07),[$(0,2)$]); content((3.42,5.12),[$(2,4)$])
  dot(at(2,0)); content((3.42,.33),[$(2,0)$])
  for (x,y) in ((4,2),(0,0),(4,0)) {circle(at(x,y),radius:.12,fill:white)}
  line((5.45,2.98),(5.99,3.48),stroke:.5pt + gray-text)
  content((6.05,3.53),[$(4,2)$],anchor:"west")
  content((9.75,4.37),[*射线经过的顶点（空心圆）*])
  content((9.75,3.63),[竖边：上端点，不计。]); content((9.75,3.03),[斜边：下端点，计一次。])
  content((9.75,2.08),[*底边上的射线*]); content((9.75,1.43),[跳过水平边，两条竖边各计一次。])
  content((9.75,.62),[实点 $(2,0)$ 在边上，不发射线。])
})
