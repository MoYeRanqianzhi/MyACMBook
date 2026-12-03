#include "../prelude.h"
#include "../../code/ds-adv/mo-rollback.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 0; n < 60; ++n) {
        vector<int> a(n);
        for (int &x : a)
            x = rng() % 3 ? int(rng() % 9) : INT_MAX;
        vector<pii> q;
        vector<ll> ans;
        for (int j = 0; j < 130; ++j) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r)
                swap(l, r);
            q.emplace_back(l, r);
            map<int, int> f;
            ll best = 0;
            for (int i = l; i < r; ++i)
                best = max(best, ll(a[i]) * ++f[a[i]]);
            ans.push_back(best);
        }
        assert(rangePower(a, q) == ans);
    }
}
