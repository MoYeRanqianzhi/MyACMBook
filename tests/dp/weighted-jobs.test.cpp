#include "../prelude.h"
#include "../../code/dp/weighted-jobs.cpp"

int main() {
    mt19937 rng(13111);
    assert(weightedJobs({{1,0,2000000000},{2,1,2000000000}})==4000000000LL);
    for (int rep=0;rep<300;++rep) {
        vector<tuple<int,int,ll>> a(rng()%11);
        for (auto& [r,l,w]:a) l=int(rng()%8)-4,r=l+1+rng()%4,w=int(rng()%11)-4;
        ll best=0;
        for (int mask=0;mask<(1<<sz(a));++mask) {
            ll s=0;bool ok=true;
            for (int i=0;i<sz(a);++i) if (mask>>i&1) {
                auto [r,l,w]=a[i];s+=w;
                for (int j=0;j<i;++j) if (mask>>j&1)
                    if (l<get<0>(a[j]) && get<1>(a[j])<r) ok=false;
            }
            if (ok) best=max(best,s);
        }
        assert(weightedJobs(a)==best);
    }
}
