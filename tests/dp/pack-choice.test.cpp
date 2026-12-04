#include "../prelude.h"
#include "../../code/dp/pack.cpp"
#include "../../code/dp/pack-choice.cpp"

int main() {
    mt19937 rng(20261204);
    assert(packChoice(4, {{2, 1}}) == vector<int>{0});
    assert(packChoice(2, {{2, 1}, {2, 1}}) == vector<int>{0});
    assert((packChoice(2, {{1, 2000000000}, {1, 2000000000}}) == vector<int>{0, 1}));
    for (int rep = 0; rep < 400; ++rep) {
        int cap = rng() % 18;
        vector<pair<int, ll>> a(rng() % 11);
        for (auto& [w, v] : a) w = 1 + rng() % 8, v = int(rng() % 16) - 5;
        ll best = 0; int chosen = 0;
        for (int mask = 0; mask < (1 << sz(a)); ++mask) {
            int w = 0; ll v = 0;
            for (int i = 0; i < sz(a); ++i) if (mask >> i & 1) {
                w += a[i].first; v += a[i].second;
            }
            if (w <= cap && v > best) best = v, chosen = mask;
        }
        vector<int> ids;
        for (int i = 0; i < sz(a); ++i) if (chosen >> i & 1) ids.push_back(i);
        assert(packChoice(cap, a) == ids);
    }
}
