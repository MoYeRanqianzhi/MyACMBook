#include "../prelude.h"
#include "../../code/stl-containers/adaptors-api.cpp"

int main() {
    mt19937 g(43);
    for (int n = 0; n < 55; ++n) {
        vector<int> a(n); for (int& x : a) x = int(g() % 3);
        assert(isMirror(a) == equal(all(a), a.rbegin()));
        copy_n(a.begin(), n / 2, a.rbegin()); assert(isMirror(a));
        stack<int> s; queue<int> q;
        for (int x : a) { s.emplace(x); q.emplace(x); assert(q.back() == x); }
        assert(sz(s) == n && sz(q) == n);
        for (int i = 0; i < n; ++i) {
            assert(s.top() == a[n - 1 - i] && q.front() == a[i]); s.pop(); q.pop();
        }
        assert(s.empty() && q.empty());
    }
}
