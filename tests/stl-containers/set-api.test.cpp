#include "../prelude.h"
#include "../../code/stl-containers/set-api.cpp"

int main() {
    mt19937 g(44);
    for (int n = 0; n < 45; ++n) {
        vector<int> a(n); multiset<int> ms; set<int> s;
        for (int& x : a) {
            x = int(g() % 9) - 4;
            bool fresh = !s.contains(x); assert(s.insert(x).second == fresh);
            assert(!s.emplace(x).second); assert(*ms.emplace(x) == x);
        }
        for (int x = -5; x <= 5; ++x) {
            int cnt = count(all(a), x), lo = 0, hi = 0;
            for (int y : a) { lo += y < x; hi += y <= x; }
            assert(ms.count(x) == cnt && s.count(x) == bool(cnt));
            assert((ms.find(x) != ms.end()) == bool(cnt) &&
                   ms.contains(x) == bool(cnt));
            auto [l, r] = ms.equal_range(x);
            assert(l == ms.lower_bound(x) && r == ms.upper_bound(x));
            assert(distance(ms.begin(), l) == lo && distance(ms.begin(), r) == hi);
            auto c = ms; assert(c.erase(x) == cnt && !c.contains(x));
            c = ms; auto [i, j] = c.equal_range(x); auto after = c.erase(i, j);
            assert(after == c.upper_bound(x) && sz(c) == n - cnt);
            c = ms; optional<int> ref;
            for (int y : a) if (y <= x && (!ref || *ref < y)) ref = y;
            assert(buy(c, x) == ref && sz(c) == n - bool(ref));
            if (ref) assert(c.count(*ref) + 1 == ms.count(*ref));
        }
        ms.clear(); s.clear(); assert(ms.empty() && s.empty());
    }
}
