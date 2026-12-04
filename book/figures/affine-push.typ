#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: 0.8pt + ink)
  let node(x,y,sum,tag,active) = {
    rect((x - .87,y - .52),(x + .87,y + .52),fill:white)
    rect((x - .87,y - .52),(x + .87,y),fill:if active {gray-fill-strong} else {white})
    content((x,y + .25),[和 #sum]); content((x,y - .26),tag)
  }
  for (i,dx) in (0,6.4).enumerate() {
    let x = dx + 2.4
    line((x,2.85),(x - 1.45,1.15)); line((x,2.85),(x + 1.45,1.15))
    content((x,3.96),if i == 0 {[*下传前*]} else {[*下传后*]})
    node(x,2.85,8,if i == 0 {[$2x$]} else {[$x$]},i == 0)
    node(x - 1.45,1.15,if i == 0 {2} else {4},if i == 0 {[$x+1$]} else {[$2x+2$]},true)
    node(x + 1.45,1.15,if i == 0 {2} else {4},if i == 0 {[$x$]} else {[$2x$]},i == 1)
  }
  line((5.6,.55),(5.6,4.1),stroke:.5pt+gray-rule)
  content((5.6,.05),[上格是区间和，下格是标记；白底的 $x$ 表示不变。])
})
