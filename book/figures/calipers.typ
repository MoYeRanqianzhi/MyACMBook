#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: 0.8pt + ink)
  let pts = ((1.5,.7),(5.9,.7),(5.9,4),(1.5,4))
  for y in (.7,4) {line((.3,y),(8.6,y),stroke:(dash:"dashed",thickness:.85pt))}
  line(..pts,close:true)
  line(pts.at(0),pts.at(2),stroke:.9pt+gray-text)
  line(pts.at(0),pts.at(1),stroke:1.9pt,mark:(end:">"))
  for p in pts.slice(2) {circle(p,radius:.11,fill:gray-fill-strong); circle(p,radius:.17)}
  content((1.5,.24),[$(0,0)$]); content((5.9,.24),[$(4,0)$]); content((3.7,.28),[支撑边])
  content((1.5,4.47),[$j+1$: $(0,3)$]); content((5.9,4.47),[$j$: $(4,3)$])
  content((3,2.68),[$d^2=25$]); line((7.35,.72),(7.35,3.98),mark:(start:">",end:">"))
  line((7.35,.98),(7.62,.98),(7.62,.7)); content((7.63,2.35),[宽度 3],anchor:"west")
})
