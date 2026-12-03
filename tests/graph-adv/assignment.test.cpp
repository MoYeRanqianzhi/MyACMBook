#include "../prelude.h"
#include "../../code/graph-adv/assignment.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 170; ++z) {
        int n = rng() % 8;
        vector<vector<ll>> w(n, vector<ll>(n));
        for (auto &row : w)
            for (ll &x : row)
                x = (int(rng() % 15) - 8) * 1000000000LL;
        vector<int> p(n);
        iota(all(p), 0);
        ll best = LLONG_MIN;
        do {
            ll s = 0;
            for (int i = 0; i < n; ++i)
                s += w[i][p[i]];
            best = max(best, s);
        } while (next_permutation(all(p)));
        auto [s, col] = assignment(w);
        assert(s == best);
        ll cost = 0;
        for (int i = 0; i < n; ++i)
            cost += w[i][col[i]];
        sort(all(col));
        assert(col == p && cost == s);
    }
}
