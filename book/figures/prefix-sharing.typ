#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: 0.8pt + ink)
  let boxnode(x,y,label) = {rect((x - 1.04,y - .34),(x + 1.04,y + .34),fill:white); content((x,y),label)}
  let shared = (3,.86)
  line((1.3,3.22),(.7,1.21),mark:(end:">")); line((4.7,3.22),(5.3,1.21),mark:(end:">"))
  for x in (1.3,4.7) {line((x,3.22),(3,1.22),mark:(end:">"),stroke:1.25pt)}
  for (x,t) in ((.57,[左]),(2.38,[右]),(3.62,[右]),(5.42,[左])) {content((x,2.38),t)}
  boxnode(1.3,3.48,[$R_3$：3]); boxnode(4.7,3.48,[$R_4$：4]);
  boxnode(.7,.86,[值 1：0]); boxnode(5.3,.86,[值 1：1]); boxnode(..shared,[值 2、5：3]);
  content((3,.06),[共用同一棵右子树]); content((3,4.38),[*插入第 4 个数：1*])
  line((6.75,.04),(6.75,4.59),stroke:.5pt+gray-rule)
  content((10,4.38),[*查询 `kth(1,4,2)`*])
  for (i,row) in (([值],[1],[2],[5]), ([$R_4$],[1],[1],[2]), ([$R_1$],[0],[0],[1]), ([$R_4-R_1$],[1],[1],[1])).enumerate() {
    for (j,t) in row.enumerate() {content((7.9+j*1.36,3.48 - i*.8),t)}
  }
  line((7.24,1.53),(12.59,1.53),stroke:.5pt+gray-rule)
  content((10,.09),[跳过一个 1，第 2 小是 2。])
})
