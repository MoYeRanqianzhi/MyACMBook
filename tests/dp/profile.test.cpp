#include "../prelude.h"
#include "../../code/dp/profile.cpp"

int main() {
    mt19937 g(92);
    for (int t=0;t<150;++t) {
        int h=g()%6,w=1+g()%5; vector<int> used(h*w);
        auto fill=[&](auto& self)->ll {
            int i=find(all(used),0)-used.begin(); if (i==sz(used)) return 1;
            ll ans=0; used[i]=1;
            auto tryWith=[&](int j){ if (!used[j]) { used[j]=1; ans+=self(self); used[j]=0; } };
            if (i%w+1<w) tryWith(i+1);
            if (i+w<h*w) tryWith(i+w);
            used[i]=0; return ans;
        };
        assert(domino(h,w)==fill(fill));
    }
}
