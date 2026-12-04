#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: 0.8pt + ink)
  let xs = (2.35,6.25,10.15)
  for (b,y) in (3.65,.75).enumerate() {
    for (i,cost) in (2,10).enumerate() {
      line((xs.at(i),y),(xs.at(i+1),y),stroke:if b == 0 and i == 0 {1.85pt} else {.8pt})
      content(((xs.at(i)+xs.at(i+1))/2,y + .34),str(cost))
    }
    content((1.55,y),if b == 0 {[*未用票*]} else {[*已用票*]},anchor:"east")
  }
  for i in range(2) {
    let x = xs.at(i)
    line((x + .23,3.47),(xs.at(i+1) - .25,.94),mark:(end:">",fill:ink,stroke:.65pt+ink),
      stroke:(dash:"dashed",thickness:if i == 1 {1.8pt} else {.8pt}))
    content((x + 2.68,2.42),[航班 0])
  }
  for (b,y) in (3.65,.75).enumerate() {
    for (i,x) in xs.enumerate() {
      circle((x,y),radius:.3,fill:if (b == 0 and i < 2) or (b == 1 and i == 2) {gray-fill-strong} else {white})
      content((x,y),([$A_0$],[$B_0$],[$C_0$],[$A_1$],[$B_1$],[$C_1$]).at(3*b+i))
    }
  }
  content((6.25,.03),[粗线：先走公路，再用票，费用为 2。])
})
