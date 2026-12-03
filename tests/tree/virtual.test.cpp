#include "../prelude.h"
#include "../../code/tree/hld.cpp"
#include "../../code/tree/virtual.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 1; n <= 40; ++n) {
        vector<vector<int>> g(n);
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            g[p].push_back(i);
            g[i].push_back(p);
        }
        HLD h(g, rng() % n);
        for (int z = 0; z < 30; ++z) {
            vector<int> key(rng() % (n + 1));
            for (int &v : key)
                v = rng() % n;
            set<int> s(all(key));
            for (int a : key)
                for (int b : key) {
                    set<int> anc;
                    for (int i = a; i >= 0; i = h.par[i])
                        anc.insert(i);
                    int i = b;
                    while (!anc.count(i))
                        i = h.par[i];
                    s.insert(i);
                }
            auto t = virtualTree(h, key);
            assert(sz(t) == sz(s));
            set<int> got;
            for (auto [u, p] : t) {
                got.insert(u);
                int i = h.par[u];
                while (i >= 0 && !s.count(i))
                    i = h.par[i];
                assert(i == p);
            }
            assert(s == got);
        }
    }
}
