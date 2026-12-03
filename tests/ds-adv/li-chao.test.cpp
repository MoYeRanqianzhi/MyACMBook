#include "../prelude.h"
#include "../../code/ds-adv/li-chao.cpp"

int main() {
    mt19937 rng(94723);
    for (int n = 1; n < 20; ++n) {
        vector<int> x(n);
        for (int &i : x)
            i = int(rng() % 25) - 12;
        LiChao t(x);
        vector<pair<ll, ll>> f;
        assert(!t.get(x[0]));
        for (int j = 0; j < 80; ++j) {
            ll k = int(rng() % 11) - 5, b = int(rng() % 101) - 50;
            if (!j)
                b = LLONG_MAX, k = 0;
            t.add(k, b);
            f.emplace_back(k, b);
            for (int i : x) {
                ll y = LLONG_MAX;
                for (auto [a, c] : f)
                    y = min(y, a * i + c);
                assert(t.get(i) == y);
            }
        }
    }
}
