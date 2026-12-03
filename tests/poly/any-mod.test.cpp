#include "../prelude.h"
#include "../../code/poly/ntt.cpp"
#include "../../code/poly/any-mod.cpp"

int main() {
    mt19937 rng(313);
    for (int t = 0; t < 125; t++) {
        int mods[] = {1, 2, 12, 998244353, 1000000007, INT_MAX};
        int m = mods[t % 6];
        vector<int> a(rng() % 32), b(rng() % 40);
        for (int& x : a)
            x = (int)rng();
        for (int& x : b)
            x = (int)rng();
        if (t == 5) {
            a = {INT_MIN, INT_MAX, -1, 1};
            b = a;
        }
        vector<int> w(a.empty() || b.empty() ? 0 : sz(a) + sz(b) - 1);
        for (int i = 0; i < sz(a); i++)
            for (int j = 0; j < sz(b); j++) {
                ll v = (w[i + j] + (ll)a[i] * b[j]) % m;
                w[i + j] = v < 0 ? v + m : v;
            }
        assert(anyProduct(a, b, m) == w);
    }
}
