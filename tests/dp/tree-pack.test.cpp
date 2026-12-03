#include "../prelude.h"
#include "../../code/dp/tree-pack.cpp"

int main() {
    mt19937 g(421);
    for (int t=0;t<320;++t) {
        int n=g()%11,c=g()%17; vector<int> p(n),w(n); vector<ll> v(n);
        for (int i=0;i<n;++i) { p[i]=int(g()%(i+1))-1; w[i]=1+g()%6; v[i]=int(g()%20)-7; }
        ll best=0;
        for (int s=0;s<(1<<n);++s) {
            ll val=0; int cost=0; bool ok=true;
            for (int i=0;i<n;++i) if (s>>i&1) {
                if (p[i]>=0 && !(s>>p[i]&1)) ok=false;
                val+=v[i]; cost+=w[i];
            }
            if (ok && cost<=c) best=max(best,val);
        }
        assert(treePack(p,w,v,c)==best);
    }
}
