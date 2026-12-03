#include "../prelude.h"
#include "../../code/graph/matrix-paths.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 300; ++z) {
        int n = rng() % 10;
        vector<vector<ll>> w(n, vector<ll>(n, LINF));
        vector<bitset<12>> g(n);
        vector<int> pot(n);
        for (int &x : pot)
            x = int(rng() % 101) - 50;
        for (int i = 0; i < n; ++i) {
            w[i][i] = 0;
            for (int j = 0; j < n; ++j)
                if (rng() % 4 == 0) {
                    g[i].set(j);
                    w[i][j] = min(w[i][j], ll(rng() % 7) + pot[j] - pot[i]);
                }
        }
        auto d = floyd(w);
        auto r = closure(g);
        for (int s = 0; s < n; ++s) {
            vector<ll> a(n, LINF);
            a[s] = 0;
            for (int k = 1; k < n; ++k) {
                auto b = a;
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        if (a[i] != LINF && w[i][j] != LINF)
                            b[j] = min(b[j], a[i] + w[i][j]);
                a = b;
            }
            assert(a == d[s]);
            vector<int> q;
            bitset<12> v = g[s];
            for (int i = 0; i < n; ++i)
                if (v[i])
                    q.push_back(i);
            for (int t = 0; t < sz(q); ++t)
                for (int i = 0; i < n; ++i)
                    if (g[q[t]][i] && !v[i])
                        v.set(i), q.push_back(i);
            assert(v == r[s]);
        }
    }
    assert(floyd({{-1}})[0][0] < 0);
}
