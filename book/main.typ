#import "theme/theme.typ": *

#show: book.with(title: "MyACMBook")

#cover(
  title: "MyACMBook",
  name: "墨叶比赛用书",
  subtitle: "ICPC / CCPC 现场速查：模板、函数手册、算法与技巧",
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
#include "chapters/18-problems-cn.typ"
#include "chapters/19-problems-intl.typ"
#include "chapters/20-appendix.typ"
