#include "../prelude.h"
#include "../../code/stl-containers/chash.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    unordered_map<ll, int, SafeHash> um;
    map<ll, int> ref;
    for (ll x : {LLONG_MIN, 0LL, LLONG_MAX}) um[x]++, ref[x]++;
    for (int r = 0; r < 2000; r++) {
        ll k = rnd(-50, 50);
        if (r % 3) um[k]++, ref[k]++;
        else assert(um.erase(k) == ref.erase(k));
        assert(um.size() == ref.size());
        for (auto [x, count] : ref) assert(um.at(x) == count);
    }
}
