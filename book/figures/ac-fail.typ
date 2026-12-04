#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: 0.8pt + ink)
  let ys = (3.85,2.25,.65)
  for i in range(2) {
    let y = ys.at(i); let z = ys.at(i+1)
    line((2.2,y - .32),(2.2,z + .32),mark:(end:">",fill:ink,stroke:.65pt+ink)); content((1.82,(y+z)/2),[$a$])
    bezier((2.52,z),(2.52,y),(3.48,z),(3.48,y),stroke:(dash:"dashed"),mark:(end:">",fill:ink,stroke:.65pt+ink))
    content((3.56,(y+z)/2),[`fail`],anchor:"west")
  }
  bezier((1.94,.48),(1.94,.82),(.65,-.15),(.65,1.42),stroke:(dash:"dotted",thickness:1pt),mark:(end:">",fill:ink,stroke:.65pt+ink))
  content((.77,.68),[$a$])
  for (i,y) in ys.enumerate() {
    circle((2.2,y),radius:.32,fill:if i==0 {white} else {gray-fill})
    content((2.2,y),([根],[`a`],[`aa`]).at(i))
  }
  line((4.95,.15),(4.95,4.3),stroke:.5pt+gray-rule)
  content((6.7,4.0),[*状态*]); content((8.65,4.0),[*停留次数*]); content((11.0,4.0),[*汇总后*])
  for (i,y) in (2.25,.65).enumerate() {
    content((6.7,y),([`a`],[`aa`]).at(i)); content((8.65,y),([1],[2]).at(i));
    content((11.0,y),([$1+2=3$],[2]).at(i))
  }
  content((6.7,3.05),[根]); content((8.65,3.05),[0]); content((11.0,3.05),[不是模式])
  line((5.8,3.52),(12.05,3.52),stroke:.5pt+gray-rule)
})
