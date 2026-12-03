#include "../prelude.h"
#include "../../code/ds/running-median.cpp"

int main() {
    mt19937_64 rng(20251203);
    for (int r = 0; r < 200; r++) {
        RunningMedian t;
        vector<ll> a;
        assert(!t.median());
        for (int q = 0; q < 100; q++) {
            ll x = q == 0 ? LLONG_MIN : q == 1 ? LLONG_MAX : int(rng() % 31) - 15;
            t.add(x);
            a.insert(upper_bound(a.begin(), a.end(), x), x);
            assert(t.median() == a[(a.size() - 1) / 2]);
        }
    }
}
