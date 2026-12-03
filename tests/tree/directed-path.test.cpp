#include "../prelude.h"
#include "../../code/tree/hld.cpp"
#include "../../code/tree/directed-path.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 1; n <= 45; ++n) {
        vector<vector<int>> g(n);
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            g[i].push_back(p);
            g[p].push_back(i);
        }
        HLD h(g, rng() % n);
        vector<int> at(n);
        for (int i = 0; i < n; ++i)
            at[h.pos[i]] = i;
        for (int j = 0; j < 100; ++j) {
            int u = rng() % n, v = rng() % n;
            vector<int> par(n, -1), q{u};
            par[u] = u;
            for (int i = 0; i < n; ++i)
                for (int y : g[q[i]])
                    if (par[y] < 0)
                        par[y] = q[i], q.push_back(y);
            vector<int> want{v};
            while (want.back() != u)
                want.push_back(par[want.back()]);
            reverse(all(want));
            vector<int> out;
            for (auto [l, r, rev] : directedPath(h, u, v))
                if (rev) {
                    for (int i = r; i >= l; --i)
                        out.push_back(at[i]);
                } else
                    for (int i = l; i <= r; ++i)
                        out.push_back(at[i]);
            assert(out == want);
        }
    }
}
