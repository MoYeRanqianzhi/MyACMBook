#include "../prelude.h"
#include "../../code/ds-adv/mo-time.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 0; n < 33; ++n) {
        vector<int> a(n), cur;
        for (int &x : a)
            x = rng() % 5;
        cur = a;
        vector<Change> e;
        vector<TimedQuery> q;
        vector<int> ans;
        for (int i = 0; i < 100; ++i) {
            if (n && rng() % 3 == 0) {
                int p = rng() % n, x = rng() % 5;
                e.push_back({p, cur[p], x});
                cur[p] = x;
            } else {
                int l = rng() % (n + 1), r = rng() % (n + 1);
                if (l > r)
                    swap(l, r);
                q.push_back({l, r, sz(e)});
                ans.push_back(sz(set<int>(cur.begin() + l, cur.begin() + r)));
            }
        }
        assert(timedDistinct(a, 5, e, q) == ans);
    }
}
