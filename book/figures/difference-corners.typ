#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: .8pt + ink)
  let at(i,j)=(1.3+j*1.34,3.65 - i*1.16)
  rect(at(2,1),at(0,3),fill:gray-fill-strong,stroke:none)
  for j in range(4) {
    line(at(0,j),at(2,j),stroke:if j==3 {(dash:"dashed",thickness:1pt)} else {.75pt})
    content((1.3+j*1.34,4.28),str(j))
  }
  for i in range(3) {
    line(at(i,0),at(i,3),stroke:if i==2 {(dash:"dashed",thickness:1pt)} else {.75pt})
    content((.7,3.65 - i*1.16),str(i))
  }
  for (i,j,v) in ((0,1,[+7]),(0,3,[$-7$]),(2,1,[$-7$]),(2,3,[+7])) {
    let (x,y)=at(i,j); circle((x,y),radius:.245,fill:white); content((x,y),v)
  }
  content((.57,4.32),[行／列]); content((8.8,3.66),[*原矩阵：2 行 3 列*])
  content((8.8,2.87),[有底纹的四格各加 7。]); content((8.8,2.10),[圆圈标的是差分坐标，不是格子。])
  content((8.8,1.32),[行 2 和列 3 只存差分，不属于原矩阵。]);
  content((5.99,.53),[更新范围：行 $[0,2)$，列 $[1,3)$。])
})
