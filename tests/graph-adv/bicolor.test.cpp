#include "../prelude.h"
#include "../../code/graph-adv/bicolor.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 250; ++z) {
        int n = rng() % 9;
        vector<vector<int>> g(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j <= i; ++j)
                if (rng() % 5 == 0) {
                    g[i].push_back(j);
                    g[j].push_back(i);
                }
        auto valid = [&](int s) {
            for (int i = 0; i < n; ++i)
                for (int j : g[i])
                    if (((s >> i) ^ (s >> j)) % 2 == 0)
                        return false;
            return true;
        };
        bool ok = false;
        for (int s = 0; s < (1 << n); ++s)
            ok |= valid(s);
        auto c = bicolor(g);
        assert(bool(c) == ok);
        if (c) {
            int s = 0;
            for (int i = 0; i < n; ++i)
                s |= (*c)[i] << i;
            assert(valid(s));
        }
    }
}
