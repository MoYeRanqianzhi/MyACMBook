#include "../prelude.h"
#include "../../code/basic/window.cpp"

int main() {
    mt19937 g(17);
    for (int t=0;t<700;++t) {
        vector<ll> a(g()%18); for (ll& x:a) x=g()%9;
        ll k=g()%30; int best=0;
        for (int i=0;i<sz(a);++i) for (int j=i;j<sz(a);++j)
            if (accumulate(a.begin()+i,a.begin()+j+1,0LL)<=k) best=max(best,j-i+1);
        assert(longestBudget(a,k)==best);
    }
}
