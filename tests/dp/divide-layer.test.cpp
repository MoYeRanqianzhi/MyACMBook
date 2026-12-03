#include "../prelude.h"
#include "../../code/dp/divide-layer.cpp"

int main() {
    mt19937 rng(99);
    for (int t=0;t<180;++t) {
        int n=1+rng()%24; vector<ll> s(n+1),p(n+1,LINF); p[0]=0;
        for (int i=0;i<n;++i) s[i+1]=s[i]+rng()%7;
        auto w=[&](int l,int r){ ll v=s[r]-s[l]; return v*v; };
        for (int d=1;d<=n;++d) {
            auto got=divideLayer(p,d,w); vector<ll> next(n+1,LINF);
            for (int j=d;j<=n;++j) for (int k=d-1;k<j;++k)
                if (p[k]!=LINF) next[j]=min(next[j],p[k]+w(k,j));
            assert(got==next); p=next;
        }
    }
}
