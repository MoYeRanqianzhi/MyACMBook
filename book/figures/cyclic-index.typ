#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: .8pt + ink)
  let cell(x,y,val,idx) = {
    rect((x - .49,y - .32),(x + .49,y + .32),fill:white)
    content((x,y),str(val)); content((x,y + .57),str(idx))
  }
  content((6.3,4.55),[*左移一位：在双份数组里取下标 1、2、3*])
  content((1.82,3.58),[$A$ 零指示],anchor:"east"); content((1.82,1.24),[$B$ 零指示#h(.2em)（倒序）],anchor:"east")
  for (i,v) in (1,0,1,1,0,1).enumerate() {cell(2.65+i,3.56,v,i)}
  rect((3.12,3.19),(6.18,3.93),stroke:1.4pt)
  for (i,v) in (1,1,0).enumerate() {cell(3.65+i,1.25,v,i)}
  for i in range(3) {
    line((3.65+i,3.16),(5.65 - i,1.99),stroke:if i==1 {(dash:"dashed",thickness:.9pt)} else {.9pt})
  }
  content((10.1,3.69),[*相乘的下标*]); content((12.65,3.69),[*乘积*])
  for (i,t) in ([$(1,2)$],[$(2,1)$],[$(3,0)$]).enumerate() {
    content((10.1,3.02 - i*.65),t); content((12.65,3.02 - i*.65),str((0,1,1).at(i)))
  }
  content((7.2,.34),[每对下标之和都是 $3=3-1+1$，下标 3 的系数为 $0+1+1=2$。])
})
