#include "../prelude.h"
#include "../../code/ds-adv/mo-delete.cpp"

int main() {
    mt19937 rng(1407);
    for (int n = 0; n <= 90; ++n) {
        vector<int> a(n);
        iota(all(a), 0);
        shuffle(all(a), rng);
        for (int pass = 0; pass < 2; ++pass) {
            if (pass) for (int& x : a) x = rng() % 8 ? int(rng() % 13) : INT_MAX;
            vector<pii> q = {{0, n}, {n, n}};
            for (int l = 0; l < n; ++l) q.emplace_back(l, l + 1);
            int b = max(1, int(sqrt(n)));
            for (int i = 0; i < 240; ++i) {
                int l = rng() % (i < 160 && n ? b : n + 1);
                q.emplace_back(l, l + rng() % (n - l + 1));
            }
            shuffle(all(q), rng);
            vector<int> want;
            for (auto [l, r] : q) {
                set<int> seen(a.begin() + l, a.begin() + r);
                int x = 0;
                while (seen.count(x)) ++x;
                want.push_back(x);
            }
            assert(rangeMex(a, q) == want);
            assert(rangeMex(a, {}).empty());
        }
    }
}
