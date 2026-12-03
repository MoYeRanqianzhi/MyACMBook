#include "../prelude.h"
#include "../../code/stl-containers/list-api.cpp"

int main() {
    mt19937 g(56);
    for (int n = 0; n < 45; ++n) {
        vector<int> ref(n); for (int& x : ref) x = int(g() % 9);
        list<int> a(all(ref)), b;
        a.push_front(INT_MIN); a.push_back(INT_MAX);
        assert(a.front() == INT_MIN && a.back() == INT_MAX);
        a.pop_front(); a.pop_back();
        auto p = a.insert(a.end(), 9); finish(a, b, p);
        assert(b.begin() == p && *p == 9 && sz(a) == n);
        a.splice(a.end(), b); assert(b.empty() && a.erase(p) == a.end());
        set<int, greater<int>> keys(all(ref));
        a.sort(); assert(a.unique() == ref.size() - keys.size());
        assert(a.remove(3) == keys.erase(3)); a.reverse();
        assert(equal(all(a), all(keys))); a.reverse();
        b = {-1, 10}; a.merge(b); assert(b.empty());
        vector<int> merged(keys.rbegin(), keys.rend());
        merged.insert(merged.begin(), -1); merged.push_back(10);
        assert(equal(all(a), all(merged)));
    }
}
