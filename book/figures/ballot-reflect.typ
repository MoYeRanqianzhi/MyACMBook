#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: .8pt + ink)
  let walk(x,levels,title,word,hit) = {
    let at(i,h)=(x+i*1.06,2.42+h*.59)
    content((x+2.12,4.6),title); content((x+2.12,4.02),word)
    line(at(0,-2.2),at(0,2.3),mark:(end:">")); line(at(0,0),at(4.4,0),mark:(end:">"))
    for h in (-2,-1,0,1,2) {content((x - .28,2.42+h*.59),str(h))}
    for i in range(5) {content((x+i*1.06,.61),str(i))}
    for i in range(4) {
      line(at(i,levels.at(i)),at(i+1,levels.at(i+1)),stroke:if i==0 {1.9pt} else {.95pt})
    }
    for (i,h) in levels.enumerate() {circle(at(i,h),radius:.055,fill:ink)}
    circle(at(1,hit),radius:.15); content((x+2.1,.12),[步数])
  }
  walk(.45,(0,1,2,1,0),[*原路径：首次到达 $k+1=1$*],[白 白 黑 黑],1)
  walk(7.25,(0,-1,0,-1,-2),[*只互换第一步的黑白*],[黑 白 黑 黑],-1)
  content((6.0,2.38),[$arrow.r$]);
})
