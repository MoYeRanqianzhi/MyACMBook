#include "../prelude.h"
#include "../../code/ds/st.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    for (int r = 0; r < 200; r++) {
        int n = rnd(1, 40);
        vector<ll> a(n);
        for (auto& x : a) x = rnd(-100, 100);
        a.front() = LLONG_MIN;
        a.back() = LLONG_MAX;
        SparseTable<ll> mn(a), mx(a, [](const ll& x, const ll& y) { return max(x, y); });
        for (int q = 0; q < 30; q++) {
            int l = rnd(0, n - 1), rr = rnd(l, n - 1);
            assert(mn.query(l, rr) == *min_element(a.begin() + l, a.begin() + rr + 1));
            assert(mx.query(l, rr) == *max_element(a.begin() + l, a.begin() + rr + 1));
        }
    }
}
