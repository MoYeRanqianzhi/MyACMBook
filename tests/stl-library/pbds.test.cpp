#include "../prelude.h"
#include "../../code/stl-library/pbds.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    ordered_set<int> os;
    set<int> sref;
    for (int x : {INT_MIN, INT_MAX}) os.insert(x), sref.insert(x);
    for (int r = 0; r < 1000; r++) {
        int x = rnd(0, 100);
        if (rnd(0, 1)) os.insert(x), sref.insert(x);
        else os.erase(x), sref.erase(x);
        int y = rnd(0, 100);
        assert((int)os.order_of_key(y) == (int)distance(sref.begin(), sref.lower_bound(y)));
        if (!sref.empty()) {
            int idx = rnd(0, sref.size() - 1);
            assert(*os.find_by_order(idx) == *next(sref.begin(), idx));
        }
    }
    assert(os.find_by_order(os.size()) == os.end());
    assert(os.size() == sref.size());
}
