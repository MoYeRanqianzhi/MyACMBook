#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: .8pt + ink)
  let arr = (end: ">", fill: ink, stroke: .7pt + ink)
  let link = (dash: "dashed", thickness: .85pt, paint: ink)
  let node(x,y,i,clone:false) = {
    circle((x,y),radius:.27,fill:if clone {gray-fill-strong} else {white})
    content((x,y),str(i))
  }
  content((1.6,4.65),[*读完 `ab`：字母转移*]); content((8.95,4.65),[*再读一个 `b`*])
  line((3.8,.08),(3.8,4.67),stroke:.45pt + gray-rule)
  for (i,x) in (0,1.5,3).enumerate() { node(x,3.1,i) }
  for (x,c) in ((0,[`a`]),(1.5,[`b`])) {
    line((x + .28,3.1),(x + 1.21,3.1),mark:arr); content((x + .75,3.43),c)
  }
  line((0,2.82),(0,2.13),(3,2.13),(3,2.82),mark:arr); content((1.5,2.38),[`b`])
  content((1.5,1.43),[状态 2：`ab` 和 `b`]); content((1.5,.85),[都结束在下标 1])
  let xs = (4.65,7.25,9.85,12.45)
  for (i,x) in xs.enumerate() { node(x,3.1,i) }
  for (i,c) in ([`a`],[`b`],[`b`]).enumerate() {
    let x=xs.at(i); line((x + .28,3.1),(x + 2.32,3.1),mark:arr)
    content((x + 1.3,3.38),c)
  }
  node(8.5,1.4,4,clone:true)
  line((4.87,2.93),(8.24,1.48),mark:arr); content((6.08,2.69),[`b`])
  line((8.76,1.50),(12.19,2.98),mark:arr); content((10.98,2.28),[`b`])
  line((7.25,3.39),(7.25,3.99),(4.65,3.99),(4.65,3.39),stroke:link,mark:arr)
  line((8.2,1.32),(4.65,1.32),(4.65,2.8),stroke:link,mark:arr)
  line((9.85,2.81),(8.68,1.63),stroke:link,mark:arr)
  line((12.45,2.8),(12.45,1.32),(8.8,1.32),stroke:link,mark:arr)
  content((9.6,3.95),[2：`ab`，结束在 1]); content((8.5,.8),[4：`b`，结束在 1、2])
  content((8.7,.12),[按编号 0 到 4，最长长度依次是 0、1、2、3、1。])
})
