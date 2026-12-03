#include "../prelude.h"
#include "../../code/ds/seg-kth.cpp"

int main() {
    mt19937_64 rng(20251203);
    CountSeg empty(0);
    assert(empty.kth(0) == 0 && empty.kth(1) == 0);
    CountSeg big(3);
    big.add(3, LLONG_MAX);
    assert(big.kth(LLONG_MAX) == 3);
    for (int r = 0; r < 180; r++) {
        int m = r % 25 + 1;
        CountSeg t(m);
        multiset<int> s;
        for (int q = 0; q < 100; q++) {
            int x = 1 + rng() % m;
            auto it = s.find(x);
            if (it != s.end() && rng() % 3 == 0) s.erase(it), t.add(x, -1);
            else s.insert(x), t.add(x, 1);
            assert(t.kth(-1) == 0 && t.kth(0) == 0 && t.kth(s.size() + 1) == 0);
            ll k = 0;
            for (int v : s) assert(t.kth(++k) == v);
        }
    }
}
