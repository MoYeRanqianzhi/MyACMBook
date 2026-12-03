#include "../prelude.h"
#include "../../code/ds-adv/link-cut.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 1; n < 16; ++n) {
        LinkCut t(n);
        vector<vector<int>> g(n + 1, vector<int>(n + 1));
        vector<ll> a(n + 1);
        for (int j = 0; j < 1300; ++j) {
            int x = 1 + rng() % n, y = 1 + rng() % n;
            vector<int> p(n + 1, -1), q{x};
            p[x] = 0;
            for (int i = 0; i < sz(q); ++i)
                for (int v = 1; v <= n; ++v)
                    if (g[q[i]][v] && p[v] < 0)
                        p[v] = q[i], q.push_back(v);
            switch (rng() % 4) {
            case 0:
                assert(t.link(x, y) == (p[y] < 0));
                if (p[y] < 0)
                    g[x][y] = g[y][x] = 1;
                break;
            case 1:
                assert(t.cut(x, y) == bool(g[x][y]));
                g[x][y] = g[y][x] = 0;
                break;
            case 2:
                a[x] = int(rng() % 201) - 100;
                t.set(x, a[x]);
                break;
            default:
                assert((t.root(x) == t.root(y)) == (p[y] >= 0));
                if (p[y] >= 0) {
                    ll s = 0;
                    for (int v = y; v; v = p[v])
                        s += a[v];
                    assert(t.sum(x, y) == s);
                }
            }
        }
    }
}
