#include "../prelude.h"
#include "../../code/number-theory/exgcd.cpp"
#include "../../code/number-theory/box-solutions.cpp"

int main() {
    mt19937 rng(13122);
    for (int rep=0;rep<5000;++rep) {
        ll a=1+rng()%13,b=1+rng()%13,c=int(rng()%101)-50;
        ll xl=int(rng()%17)-8,xr=xl+rng()%9,yl=int(rng()%17)-8,yr=yl+rng()%9;
        int ans=0;for(ll x=xl;x<=xr;++x) for(ll y=yl;y<=yr;++y) ans+=a*x+b*y==c;
        assert(boxSolutions(a,b,c,xl,xr,yl,yr)==ans);
    }
    // 特解缩放超过 64 位，但指定的盒子中只有 (2^60,0)。
    ll x=1LL<<60;assert(boxSolutions(5,13,5*x,x,x,0,0)==1);
    assert(boxSolutions(1,1,-1,LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX)==(__int128(1)<<64));
}
