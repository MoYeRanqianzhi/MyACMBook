#include "../prelude.h"
#include "../../code/geometry/geo.cpp"
#include "../../code/geometry/exact.cpp"
#include "../../code/geometry/locate.cpp"
int main() {
    mt19937 g(452);
    for(int t=0;t<1000;t++) {
        int x=g()%8+2, y=g()%8+2, a=1+g()%(x-1), b=1+g()%(y-1);
        vector<Pt> p{{0,0},{x,0},{x,b},{a,b},{a,y},{0,y}};
        if (g()%2) reverse(all(p));
        for (int i=-1;i<=x+1;i++) for (int j=-1;j<=y+1;j++) {
            bool in=i>=0 && j>=0 && i<=x && j<=y && (i<=a || j<=b);
            bool strict=i>0 && j>0 && i<x && j<y && (i<a || j<b);
            assert(locate(p,{i,j}) == (strict ? 1 : in ? 0 : -1));
        }
    }
    assert(locate({}, {})==-1 && locate({{0,0}}, {})==0);
}
