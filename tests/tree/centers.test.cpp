#include "../prelude.h"
#include "../../code/tree/preorder.cpp"
#include "../../code/tree/centers.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 1; n < 42; ++n) {
        vector<vector<int>> g(n);
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            g[i].push_back(p);
            g[p].push_back(i);
        }
        auto [ends, c] = centers(g);
        int diam = 0;
        vector<int> want;
        for (int s = 0; s < n; ++s) {
            vector<int> d(n, -1), q{s};
            d[s] = 0;
            for (int i = 0; i < sz(q); ++i)
                for (int v : g[q[i]])
                    if (d[v] < 0)
                        d[v] = d[q[i]] + 1, q.push_back(v);
            diam = max(diam, *max_element(all(d)));
            vector<char> seen(n);
            seen[s] = 1;
            int big = 0;
            for (int v : g[s]) {
                q = {v};
                seen[v] = 1;
                for (int i = 0; i < sz(q); ++i)
                    for (int w : g[q[i]])
                        if (!seen[w])
                            seen[w] = 1, q.push_back(w);
                big = max(big, sz(q));
            }
            if (big <= n / 2)
                want.push_back(s);
        }
        TreeOrder t(g, ends.first);
        assert(t.dep[ends.second] == diam && want == c);
    }
}
