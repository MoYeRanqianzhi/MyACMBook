#include "../prelude.h"
#include "../../code/graph-adv/scc.cpp"
#include "../../code/graph-adv/two-sat.cpp"

int main() {
    mt19937 rng(94723);
    for (int z = 0; z < 400; ++z) {
        int n = rng() % 8;
        TwoSat t(n);
        vector<pii> clauses;
        if (n)
            for (int j = rng() % 22; j--;) {
                int a = rng() % (2 * n), b = rng() % (2 * n);
                t.either(a, b);
                clauses.emplace_back(a, b);
            }
        auto ok = [&](int m) {
            for (auto [a, b] : clauses)
                if (((m >> (a / 2) & 1) != (a & 1)) && ((m >> (b / 2) & 1) != (b & 1)))
                    return false;
            return true;
        };
        bool exists = false;
        for (int m = 0; m < (1 << n); ++m)
            exists |= ok(m);
        auto a = t.solve();
        assert(bool(a) == exists);
        if (a) {
            int mask = 0;
            for (int i = 0; i < n; ++i)
                mask |= (*a)[i] << i;
            assert(ok(mask));
        }
    }
}
