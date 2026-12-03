#include "../prelude.h"
#include "../../code/basic/jump.cpp"

int main() {
    mt19937 g(177);
    for (int t=0;t<150;++t) {
        int n=1+g()%19, k=g()%140; vector<int> a(n);
        for (int& y:a) y=g()%n;
        Jump j(a,k);
        for (int x=0;x<n;++x) {
            int y=x;
            for (int i=0;i<=k;++i) { assert(j.go(x,i)==y); y=a[y]; }
        }
    }
    assert(Jump({1,0},ULLONG_MAX).go(1,ULLONG_MAX)==0);
}
