#include "../prelude.h"
#include "../../code/stl-containers/iterator-api.cpp"

int main() {
    mt19937 g(73);
    for (int n = 0; n <= 24; ++n) {
        vector<int> c(n);
        for (int& x : c) x = int(g());
        assert(c.empty() == (n == 0) && int(c.size()) == n);
        assert(distance(c.begin(), c.end()) == n);
        assert(equal(c.cbegin(), c.cend(), c.begin(), c.end()));
        for (int k = 0; k <= n + 2; ++k) {
            vector<int> ref;
            for (int j = n - 1; j >= max(0, n - k); --j) ref.push_back(c[j]);
            assert(lastFirst(c, k) == ref);
        }
        auto it = c.begin(); advance(it, n);
        assert(it == c.end() && prev(it, n) == c.begin());
        assert(next(c.rbegin(), n) == c.rend());
    }
}
