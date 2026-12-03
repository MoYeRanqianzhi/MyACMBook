#include "../prelude.h"
#include "../../code/poly/ntt.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    for (int r = 0; r < 200; r++) {
        int n = rnd(0, 40), m = rnd(0, 40);
        vector<int> a(n), b(m);
        for (auto& x : a) x = rnd(0, NTT_MOD - 1);
        for (auto& x : b) x = rnd(0, NTT_MOD - 1);
        vector<int> want(n && m ? n + m - 1 : 0);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) want[i + j] = int((want[i + j] + 1LL * a[i] * b[j]) % NTT_MOD);
        assert(multiply(a, b) == want);
    }
}
