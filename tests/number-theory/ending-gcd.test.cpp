#include "../prelude.h"
#include "../../code/number-theory/ending-gcd.cpp"

int main() {
    mt19937 rng(13121);
    for (int rep=0;rep<400;++rep) {
        vector<int> a(rng()%40);vector<pii> prev;
        for (int i=0;i<sz(a);++i) {
            a[i]=1+rng()%120;prev=endingGcd(prev,a[i]);vector<int> expanded;
            for (auto [g,c]:prev) expanded.insert(expanded.end(),c,g);
            vector<int> want;
            for (int j=i;j>=0;--j) {
                int v=0;for(int k=j;k<=i;++k) v=gcd(v,a[k]);want.push_back(v);
            }
            assert(expanded==want);
            for (int j=1;j<sz(prev);++j) assert(prev[j-1].first>prev[j].first);
        }
    }
}
