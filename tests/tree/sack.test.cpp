#include "../prelude.h"
#include "../../code/tree/hld.cpp"
#include "../../code/tree/sack.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 1; n < 70; ++n) {
        vector<vector<int>> g(n);
        vector<int> p(n, -1), c(n);
        vector<set<int>> s(n);
        for (int i = 0; i < n; ++i) {
            if (i) {
                p[i] = rng() % i;
                g[i].push_back(p[i]);
                g[p[i]].push_back(i);
            }
            c[i] = rng() % n;
            for (int j = i; j >= 0; j = p[j])
                s[j].insert(c[i]);
        }
        auto a = subtreeColors(g, c);
        for (int i = 0; i < n; ++i)
            assert(a[i] == sz(s[i]));
    }
}
