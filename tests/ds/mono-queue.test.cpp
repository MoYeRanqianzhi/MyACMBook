#include "../prelude.h"
#include "../../code/ds/mono-queue.cpp"

int main() {
    mt19937_64 rng(20251203);
    assert(windowMin({}, 1).empty());
    assert(windowMin({LLONG_MIN, LLONG_MAX, LLONG_MAX}, 2) ==
           vector<ll>({LLONG_MIN, LLONG_MAX}));
    for (int r = 0; r < 200; r++) {
        int n = r % 41 + 1;
        vector<ll> a(n);
        for (ll& x : a) x = int(rng() % 7) - 3;
        for (int k = 1; k <= n; k++) {
            vector<ll> expected;
            for (int i = 0; i + k <= n; i++)
                expected.push_back(*min_element(a.begin() + i, a.begin() + i + k));
            assert(windowMin(a, k) == expected);
        }
        assert(windowMin(a, n + 1).empty());
    }
}
