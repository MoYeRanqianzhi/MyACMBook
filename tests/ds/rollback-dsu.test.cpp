#include "../prelude.h"
#include "../../code/ds/rollback-dsu.cpp"

int main() {
    mt19937_64 rng(20251203);
    RollbackDSU empty(0);
    empty.rollback(empty.snapshot());
    for (int r = 0; r < 180; r++) {
        int n = r % 18 + 1;
        RollbackDSU d(n);
        vector<int> id(n + 1);
        iota(id.begin(), id.end(), 0);
        vector<pair<int, vector<int>>> saved{{d.snapshot(), id}};
        for (int i = 0; i < 100; i++) {
            int u = 1 + rng() % n, v = 1 + rng() % n;
            if (i % 7 == 0) saved.emplace_back(d.snapshot(), id);
            else if (rng() % 5 == 0) {
                size_t k = rng() % saved.size();
                d.rollback(saved[k].first);
                id = saved[k].second;
                saved.resize(k + 1);
                assert(d.snapshot() == saved[k].first);
            } else {
                int from = id[v], to = id[u];
                assert(d.merge(u, v) == (from != to));
                for (int& x : id) if (x == from) x = to;
            }
            for (int x = 1; x <= n; x++) {
                assert(d.size(x) == count(id.begin() + 1, id.end(), id[x]));
                for (int y = 1; y <= n; y++) assert(d.same(x, y) == (id[x] == id[y]));
            }
        }
    }
}
