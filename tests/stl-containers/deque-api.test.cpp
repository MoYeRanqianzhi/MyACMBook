#include "../prelude.h"
#include "../../code/stl-containers/deque-api.cpp"

int main() {
    mt19937 g(54);
    for (int n = 0; n < 45; ++n) {
        vector<int> a(n), ref;
        for (int& x : a) x = int(g() % 9) - 4;
        for (int i = n - 1; i >= 0; --i) if (a[i] < 0) ref.push_back(a[i]);
        for (int x : a) if (x >= 0) ref.push_back(x);
        assert(schedule(a) == ref);
        deque<int> q(all(a)); q.push_front(INT_MIN); q.push_back(INT_MAX);
        assert(q.front() == INT_MIN && q.back() == INT_MAX);
        q.pop_front(); q.pop_back(); auto p = q.insert(q.begin() + n / 2, 11);
        assert(q[n / 2] == 11 && *p == 11); q.erase(p);
        assert(equal(all(q), all(a))); q.resize(n + 1); assert(q.back() == 0);
        q.clear(); assert(q.empty());
    }
}
