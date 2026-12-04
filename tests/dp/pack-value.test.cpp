#include "../prelude.h"
#include "../../code/dp/pack-value.cpp"

int main() {
    mt19937 rng(20261204);
    assert(packValue(3000000000LL, {{2000000000, 3}, {1000000000, 2}}) == 5);
    assert(packValue(LLONG_MAX, {{LLONG_MAX, 1}, {1, 2}}) == 2);
    assert(packValue(0, {}) == 0);
    for (int rep = 0; rep < 400; ++rep) {
        ll cap = rng() % 25;
        vector<pair<ll, int>> a(rng() % 12);
        for (auto& [w, v] : a) w = 1 + rng() % 10, v = rng() % 9;
        int best = 0;
        for (int mask = 0; mask < (1 << sz(a)); ++mask) {
            ll w = 0; int v = 0;
            for (int i = 0; i < sz(a); ++i) if (mask >> i & 1) {
                w += a[i].first; v += a[i].second;
            }
            if (w <= cap) best = max(best, v);
        }
        assert(packValue(cap, a) == best);
    }
}
