#include "../prelude.h"
#include "../../code/graph-adv/mcmf.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    for (int r = 0; r < 200; r++) {
        int n = rnd(0, 6);
        vector<vector<ll>> c(n, vector<ll>(n));
        MCMF m(2 * n + 2);
        int s = 2 * n, t = 2 * n + 1;
        for (int i = 0; i < n; i++) {
            m.add(s, i, 1, 0), m.add(n + i, t, 1, 0);
            for (int j = 0; j < n; j++) c[i][j] = rnd(-20, 20), m.add(i, n + j, 1, c[i][j]);
        }
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        ll best = LLONG_MAX;
        do {
            ll cost = 0;
            for (int i = 0; i < n; i++) cost += c[i][p[i]];
            best = min(best, cost);
        } while (next_permutation(p.begin(), p.end()));
        auto [flow, cost] = m.run(s, t);
        assert(flow == n && cost == best);
    }
}
