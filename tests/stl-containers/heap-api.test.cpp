#include "../prelude.h"
#include "../../code/stl-containers/heap-api.cpp"

int main() {
    mt19937 g(65);
    for (int n = 0; n < 55; ++n) {
        JobQueue h; priority_queue<int> hi;
        priority_queue<int, vector<int>, greater<int>> lo;
        vector<pii> ref;
        for (int i = 0; i < n; ++i) {
            int x = int(g() % 7), id = int(g() % 5);
            if (i % 2) h.push({x, id}); else h.emplace(Job{x, id});
            ref.emplace_back(x, id); hi.push(x); lo.push(x);
        }
        sort(all(ref)); assert(sz(h) == n);
        for (int i = 0; i < n; ++i) {
            assert(pii(h.top().cost, h.top().id) == ref[i]); h.pop();
            assert(hi.top() == ref[n-1-i].first && lo.top() == ref[i].first);
            hi.pop(); lo.pop();
        }
        assert(h.empty());
    }
}
