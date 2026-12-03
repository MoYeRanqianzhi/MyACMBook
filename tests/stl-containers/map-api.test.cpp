#include "../prelude.h"
#include "../../code/stl-containers/map-api.cpp"

int main() {
    mt19937 g(48);
    for (int n = 0; n < 45; ++n) {
        vector<int> a(n); for (int& x : a) x = int(g() % 7) - 3;
        auto [mp, mm] = indexKeys(a);
        for (int k = -4; k <= 4; ++k) {
            vector<int> ids;
            for (int i = 0; i < n; ++i) if (a[i] == k) ids.push_back(i);
            assert(mp.contains(k) == !ids.empty() && mp.count(k) == !ids.empty());
            assert((mp.find(k) != mp.end()) == !ids.empty());
            if (!ids.empty()) assert(mp.at(k) == sz(ids));
            auto [l, r] = mm.equal_range(k); vector<int> got;
            for (auto it = l; it != r; ++it) got.push_back(it->second);
            assert(got == ids);
            auto lo = mp.lower_bound(k), hi = mp.upper_bound(k);
            for (auto it = mp.begin(); it != lo; ++it) assert(it->first < k);
            assert((lo == mp.end() || lo->first >= k) &&
                   (hi == mp.end() || hi->first > k));
            assert(distance(lo, hi) == !ids.empty());
            auto c = mm; auto [i, j] = c.equal_range(k); c.erase(i, j);
            assert(!c.contains(k) && sz(c) == n - sz(ids));
        }
        try { (void)mp.at(55); assert(false); } catch (const out_of_range&) {}
        assert(!mp.contains(55));
        assert(mp[55] == 0); assert(!mp.insert({55, 9}).second);
        assert(!mp.emplace(55, 8).second && !mp.try_emplace(55, 4).second);
        assert(!mp.insert_or_assign(55, 7).second && mp.at(55) == 7);
        assert(mp.erase(mp.find(55)) == mp.end() && mp.erase(55) == 0);
        assert(mp.try_emplace(55, 4).second && mp.erase(55) == 1);
        mp.clear(); mm.clear(); assert(mp.empty() && mm.empty());
    }
}
