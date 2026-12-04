#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: 0.8pt + ink)
  let grid(x,title,bits,mask,kind) = {
    content((x + 1.47,3.84),title)
    for row in range(2) { for col in range(3) {
      let i = row*3 + col; let left = x + col*.98; let y = 1.65 - row*.86
      let taken = if kind == 1 {i in (0,1)} else if kind == 2 {i in (0,3)} else {false}
      rect((left,y),(left + .98,y + .86),fill:if taken {gray-fill-strong} else {white})
      if i in bits {
        content((left + .49,y + .43),([$b_0$],[$b_1$],[$b_2$]).at(bits.position(k => k == i)))
      }
    }}
    if kind == 1 {rect((x + .09,1.74),(x + 1.87,2.42),stroke:1.3pt)}
    if kind == 2 {rect((x + .09,.87),(x + .89,2.42),stroke:1.3pt)}
    let mid = x + if kind == 0 {.49} else {1.47}
    line((mid,3.09),(mid,2.56),mark:(end:">"))
    content((x + 1.47,.15),[$b_2 b_1 b_0$：#mask])
  }
  grid(0,[*处理 $(0,0)$ 之前*],(0,1,2),[`000`],0)
  grid(4.12,[*横放，移到 $(0,1)$*],(1,2,3),[`001`],1)
  grid(8.24,[*竖放，移到 $(0,1)$*],(1,2,3),[`100`],2)
})
