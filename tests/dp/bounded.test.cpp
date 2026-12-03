#include "../prelude.h"
#include "../../code/dp/bounded.cpp"

int main() {
    mt19937 rng(920);
    for (int z=0;z<700;++z) {
        int c=rng()%32,w=1+rng()%35,v=int(rng()%20)-6,m=z ? rng()%17 : INT_MAX;
        vector<ll> f(c+1); for (auto& x:f) x=int(rng()%90)-17;
        auto old=f; bounded(f,w,v,m);
        for (int j=0;j<=c;++j) {
            ll best=old[j];
            for (int t=1;t<=min(m,j/w);++t) best=max(best,old[j-t*w]+t*v);
            assert(f[j]==best);
        }
    }
}
