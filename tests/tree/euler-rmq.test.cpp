#include "../prelude.h"
#include "../../code/ds/st.cpp"
#include "../../code/tree/euler-rmq.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 1; n <= 50; ++n) {
        vector<vector<int>> g(n);
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            g[p].push_back(i);
            g[i].push_back(p);
        }
        int s = rng() % n;
        vector<int> p(n, -1), q{s};
        p[s] = s;
        for (int i = 0; i < n; ++i)
            for (int v : g[q[i]])
                if (p[v] < 0)
                    p[v] = q[i], q.push_back(v);
        EulerLCA t(g, s);
        for (int x = 0; x < n; ++x)
            for (int y = 0; y < n; ++y) {
                set<int> a{s};
                for (int i = x; i != s; i = p[i])
                    a.insert(i);
                int v = y;
                while (!a.count(v))
                    v = p[v];
                assert(t.lca(x, y) == v);
            }
    }
}
