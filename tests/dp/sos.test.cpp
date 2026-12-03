#include "../prelude.h"
#include "../../code/dp/sos.cpp"

int main() {
    mt19937 rng(16);
    for (int z=0;z<220;++z) {
        vector<ll> a(1<<(rng()%8)); for (ll& x:a) x=(int)(rng()%19)-9;
        auto f=a,g=a; sos(f); sos(g,true);
        for (int s=0;s<sz(a);++s) {
            ll sub=0,sup=0;
            for (int t=0;t<sz(a);++t) {
                if ((s&t)==t) sub+=a[t];
                if ((s&t)==s) sup+=a[t];
            }
            assert(sub==f[s] && sup==g[s]);
        }
    }
}
