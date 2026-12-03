#include "../prelude.h"
#include "../../code/basic/deadlines.cpp"

int main() {
    mt19937 g(87);
    for (int t=0;t<170;++t) {
        vector<pii> a(g()%10); for (auto& [d,p]:a) { d=g()%9; p=g()%12; }
        ll best=0;
        for (int s=0;s<(1<<sz(a));++s) {
            vector<int> d; ll sum=0;
            for (int i=0;i<sz(a);++i) if (s>>i&1) { d.push_back(a[i].first); sum+=a[i].second; }
            sort(all(d)); bool ok=true; for (int i=0;i<sz(d);++i) ok &= i+1<=d[i];
            if (ok) best=max(best,sum);
        }
        assert(deadlineProfit(a)==best);
    }
}
