#import "theme/theme.typ": *

#show: book.with(title: "算法竞赛赛场手册")

#cover(
  title: "算法竞赛赛场手册",
  latin: "A Field Manual for ICPC and CCPC",
  subtitle: "现场速查：模板、函数手册、算法与技巧",
  note: "本书为比赛现场的唯一资料而设计，书中所有代码均可直接抄写编译。",
)

#outline(title: "目录", depth: 2)

#include "chapters/01-template.typ"
#include "chapters/02-cpp.typ"
#include "chapters/03-stl-containers.typ"
#include "chapters/04-stl-library.typ"
#include "chapters/05-basic.typ"
#include "chapters/06-ds.typ"
#include "chapters/07-ds-adv.typ"
#include "chapters/08-graph.typ"
#include "chapters/09-tree.typ"
#include "chapters/10-graph-adv.typ"
#include "chapters/11-dp.typ"
#include "chapters/12-number-theory.typ"
#include "chapters/13-comb-linalg.typ"
#include "chapters/14-poly.typ"
#include "chapters/15-string.typ"
#include "chapters/16-geometry.typ"
#include "chapters/17-tricks.typ"
#include "chapters/18-appendix.typ"
