#include "../prelude.h"
#include "../../code/dp/knuth.cpp"

int main() {
    mt19937 rng(822);
    for (int t=0;t<300;++t) {
        vector<ll> a(rng()%13); int n=sz(a); for (ll& x:a) x=rng()%9;
        vector f(n,vector<ll>(n));
        for (int len=2;len<=n;++len) for (int i=0;i+len<=n;++i) {
            int j=i+len-1; ll v=accumulate(a.begin()+i,a.begin()+j+1,0LL); f[i][j]=LINF;
            for (int k=i;k<j;++k) f[i][j]=min(f[i][j],f[i][k]+f[k+1][j]+v);
        }
        assert(mergeCost(a)==(n ? f[0][n-1] : 0));
    }
}
