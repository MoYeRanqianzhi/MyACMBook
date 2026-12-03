#include "../prelude.h"
#include "../../code/dp/lis.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

int main() {
    for (int r = 0; r < 200; r++) {
        vector<int> a(rnd(0, 30));
        for (auto& x : a) x = rnd(0, 10);
        int n = a.size(), best = 0;
        vector<int> dp(n, 1);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++)
                if (a[j] < a[i]) dp[i] = max(dp[i], dp[j] + 1);
            best = max(best, dp[i]);
        }
        assert(lis(a) == best);
    }
    assert(lis(vector<int>{INT_MIN, INT_MIN, 0, INT_MAX}) == 3);
}
