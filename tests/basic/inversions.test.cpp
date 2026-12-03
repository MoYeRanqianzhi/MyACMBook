#include "../prelude.h"
#include "../../code/basic/inversions.cpp"

int main() {
    mt19937 g(319);
    for (int t=0;t<400;++t) {
        vector<ll> a(g()%35); for (ll& x:a) x=g()%7;
        if (a.size()>1) { a.front()=LLONG_MAX; a.back()=LLONG_MIN; }
        auto want=a; sort(all(want)); ll cnt=0;
        for (int i=0;i<sz(a);++i) for (int j=0;j<i;++j) cnt+=a[j]>a[i];
        assert(inversions(a)==cnt && a==want);
    }
}
