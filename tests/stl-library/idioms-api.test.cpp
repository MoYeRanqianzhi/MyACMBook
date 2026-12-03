#include "../prelude.h"
#include "../../code/stl-library/idioms-api.cpp"

int main() {
    mt19937 g(111);
    for (int n = 0; n <= 7; ++n) for (int round = 0; round < 9; ++round) {
        vector<int> a(n); for (int& x : a) x = int(g() % 5)-2;
        if (n >= 2 && !round) { a[0] = INT_MIN; a[1] = INT_MAX; }
        auto rank = ranks(a);
        for (int i = 0; i < n; ++i) {
            set<int> smaller; for (int y : a) if (y < a[i]) smaller.insert(y);
            assert(rank[i] == sz(smaller));
        }
        auto sorted = a; sort(all(sorted));
        for (int lo : {INT_MIN, -1, 0, 1, INT_MAX}) {
            for (int hi : {INT_MIN, 0, INT_MAX}) {
                auto inside = [&](int x) { return lo <= x && x <= hi; };
                assert(rangeCount(sorted, lo, hi) == count_if(all(a), inside));
            }
        }
        set<vector<int>> ref; vector<int> path; vector<bool> used(n);
        auto visit = [&](auto&& self) -> void {
            if (sz(path) == n) { ref.insert(path); return; }
            for (int i = 0; i < n; ++i) if (!used[i]) {
                used[i] = true; path.push_back(a[i]); self(self);
                path.pop_back(); used[i] = false;
            }
        };
        visit(visit); vector<vector<int>> got;
        permutations(a, [&](const auto& v){ got.push_back(v); });
        assert(equal(all(got), all(ref)));
    }
}
