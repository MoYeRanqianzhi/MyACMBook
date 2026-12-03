#include "../prelude.h"
#include "../../code/graph/forward-star.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 1; n < 25; ++n) {
        ForwardStar g(n);
        vector<vector<int>> a(n);
        for (int j = 0; j < 3 * n; ++j) {
            int u = rng() % n, v = rng() % n;
            g.add(u, v);
            a[u].push_back(v);
        }
        for (int s = 0; s < n; ++s) {
            vector<int> q{s};
            vector<char> d(n);
            d[s] = 1;
            for (int i = 0; i < sz(q); ++i)
                for (int v : a[q[i]])
                    if (!d[v])
                        d[v] = 1, q.push_back(v);
            assert(d == g.reachable(s));
        }
    }
}
