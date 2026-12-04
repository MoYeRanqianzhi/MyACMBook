#import "@preview/cetz:0.4.2"
#import "../theme/theme.typ": *

#cetz.canvas(length: 10mm, {
  import cetz.draw: *
  set-style(stroke: .8pt + ink)
  let node(p,id,key:false,faint:false) = {
    circle(p,radius:.28,fill:if key {gray-fill-strong} else {white},
      stroke:if faint {(dash:"dotted",thickness:.8pt)} else {1pt})
    if key {circle(p,radius:.21,stroke:.5pt)}
    content(p,str(id))
  }
  let p=((2.6,3.73),(2.6,2.69),(1.3,1.6),(1.3,.5),(4,1.55))
  for (a,b) in ((0,1),(1,2),(2,3),(1,4)) {line(p.at(a),p.at(b))}
  for (i,pt) in p.enumerate() {node(pt,i,key:i in (3,4),faint:i in (0,2))}
  content((2.65,4.38),[*原树*]); content((8.85,4.38),[*只保留关键点及其分叉点*])
  line((5.3,.12),(5.3,4.55),stroke:.45pt + gray-rule)
  let q=((8.85,3.58),(7.15,1.55),(10.55,1.55))
  line(q.at(0),q.at(1)); line(q.at(0),q.at(2))
  node(q.at(0),1); node(q.at(1),3,key:true); node(q.at(2),4,key:true)
  content((7.35,2.71),[长 2]); content((10.38,2.71),[长 1]);
  content((8.85,.52),[双圈是关键点，虚线圈的点不进虚树。])
})
