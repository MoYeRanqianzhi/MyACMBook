#include "../prelude.h"
#include "../../code/graph/topo.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    for (int r = 0; r < 200; r++) {
        int n = rnd(0, 12);
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        vector<vector<int>> g(n);
        vector<pair<int, int>> es;
        for (int e = n ? rnd(0, 20) : 0; e--;) {
            int i = rnd(0, n - 1), j = rnd(0, n - 1);
            if (i < j) g[perm[i]].push_back(perm[j]), es.push_back({perm[i], perm[j]});
        }
        auto ord = topo(g);
        assert((int)ord.size() == n);
        vector<int> at(n);
        vector<int> sorted = ord;
        sort(sorted.begin(), sorted.end());
        for (int i = 0; i < n; i++) {
            assert(sorted[i] == i);
            at[ord[i]] = i;
        }
        for (auto [u, v] : es) assert(at[u] < at[v]);
        if (n >= 2) {  // 加一个环
            g[perm[1]].push_back(perm[0]), g[perm[0]].push_back(perm[1]);
            assert((int)topo(g).size() < n);
        }
    }
}
