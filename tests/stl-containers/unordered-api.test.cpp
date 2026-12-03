#include "../prelude.h"
#include "../../code/stl-containers/chash.cpp"
#include "../../code/stl-containers/unordered-api.cpp"

int main() {
    mt19937 g(42);
    for (int n = 0; n < 45; ++n) {
        vector<ll> a(n); for (ll& x : a) x = int(g() % 7) - 3;
        if (n >= 2) { a[0] = LLONG_MIN; a[1] = LLONG_MAX; }
        auto mp = firstSeen(a); unordered_set<ll, SafeHash> s;
        mp.max_load_factor(0.5f); mp.reserve(n + 1);
        assert(mp.bucket_count() * mp.max_load_factor() >= n + 1);
        for (ll x : a) {
            assert(mp.at(x) == find(all(a), x) - a.begin());
            bool fresh = !s.contains(x); assert(s.insert(x).second == fresh);
            assert(s.count(x) == 1);
        }
        try { (void)mp.at(70); assert(false); } catch (const out_of_range&) {}
        assert(mp.size() == s.size() && mp.find(70) == mp.end() && mp[70] == 0);
        assert(!mp.emplace(70, 9).second && mp.at(70) == 0);
        assert(mp.erase(70) == 1 && mp.erase(70) == 0);
        if (!s.empty()) {
            auto it = s.begin(), after = next(it); ll x = *it;
            assert(s.erase(it) == after && !s.count(x));
        }
        mp.clear(); s.clear(); assert(mp.empty() && s.empty());
    }
}
