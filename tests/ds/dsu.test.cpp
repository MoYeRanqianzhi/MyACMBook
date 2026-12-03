#include "../prelude.h"
#include "../../code/ds/dsu.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    DSU empty;
    assert(empty.same(0, 0) && empty.size(0) == 1);
    for (int r = 0; r < 200; r++) {
        int n = rnd(1, 20);
        DSU d(n);
        vector<int> lab(n + 1);
        iota(lab.begin(), lab.end(), 0);
        for (int q = 0; q < 30; q++) {
            int a = rnd(1, n), b = rnd(1, n);
            bool diff = lab[a] != lab[b];
            assert(d.merge(a, b) == diff);
            int from = lab[b], to = lab[a];
            for (auto& x : lab)
                if (x == from) x = to;
            int u = rnd(1, n), v = rnd(1, n);
            assert(d.same(u, v) == (lab[u] == lab[v]));
            assert(d.size(u) == count(lab.begin() + 1, lab.end(), lab[u]));
        }
    }
}
