#include "../prelude.h"
#include "../../code/basic/ternary.cpp"

int main() {
    mt19937 gen(117);
    for (int t=0;t<700;++t) {
        ll l=(int)(gen()%60)-30, r=l+gen()%60, a=l+gen()%(r-l+1), b=a+gen()%(r-a+1);
        auto f=[&](auto x){ return max({double(a-x),double(x-b),0.0}); };
        ll arg=ternaryInt(l,r,f); double y=ternaryReal(l,r,f);
        assert(l<=arg && arg<=r && f(arg)==0);
        assert(l<=y && y<=r && f(y)<1e-10);
    }
    assert(ternaryInt(LLONG_MAX-2,LLONG_MAX,[](ll x){return -x;})==LLONG_MAX);
}
