#include "../prelude.h"
#include "../../code/dp/hull.cpp"

int main() {
    mt19937 rng(998);
    for (int t=0;t<240;++t) {
        ll m=12,x=-40; MinHull h; vector<pair<ll,ll>> lines;
        for (int i=0;i<80;++i) {
            m-=rng()%3; ll b=(int)(rng()%900)-450; h.add(m,b); lines.emplace_back(m,b);
            x+=rng()%3; __int128 best=(__int128)1<<100;
            for (auto [a,c]:lines) best=min(best,(__int128)a*x+c);
            assert(h.get(x)==best);
        }
    }
    MinHull h; h.add(4000000000LL,5000000000LL); h.add(0,-30000000000LL);
    h.add(-4000000000LL,6000000000LL); assert(h.get(0)==-30000000000LL);
    assert(h.get(4000000000LL)==-(__int128)4000000000LL*4000000000LL+6000000000LL);
}
