#include "../prelude.h"
#include "../../code/ds/mono-stack.cpp"

int main() {
    mt19937_64 rng(20251203);
    assert(nextGreater({}).empty());
    assert(nextGreater({LLONG_MIN, LLONG_MIN, LLONG_MAX, LLONG_MAX}) ==
           vector<int>({2, 2, -1, -1}));
    for (int r = 0; r < 300; r++) {
        vector<ll> a(r % 51);
        for (ll& x : a) x = int(rng() % 13) - 6;
        vector<int> expected(a.size(), -1);
        for (int i = 0; i < (int)a.size(); i++)
            for (int j = i + 1; j < (int)a.size(); j++)
                if (a[j] > a[i]) { expected[i] = j; break; }
        assert(nextGreater(a) == expected);
    }
}
