#include "../prelude.h"
#include "../../code/poly/ntt.cpp"
#include "../../code/poly/fps-core.cpp"

int main() {
    mt19937 rng(123);
    int p = NTT_MOD;
    for (int t = 0; t < 150; t++) {
        int n = rng() % 42;
        Poly a(max(n, 1));
        for (int& x : a)
            x = rng() % p;
        a[0] = 1 + rng() % (p - 1);
        auto b = fpsInv(a, n);
        for (int k = 0; k < n; k++) {
            ll v = 0;
            for (int i = 0; i <= k; i++)
                v = (v + (ll)a[i] * b[k - i]) % p;
            assert(v == (k == 0));
        }
        a[0] = 1;
        auto l = fpsLog(a, n);
        if (n)
            assert(!l[0]);
        // A * (ln A)' = A'，用朴素卷积逐项验算。
        for (int k = 1; k < n; k++) {
            ll v = 0;
            for (int i = 1; i <= k; i++)
                v = (v + (ll)i * l[i] % p * a[k - i]) % p;
            assert(v == (ll)k * a[k] % p);
        }
        a[0] = 0;
        auto e = fpsExp(a, n);
        if (n)
            assert(e[0] == 1);
        for (int k = 1; k < n; k++) {
            ll v = 0;
            for (int i = 1; i <= k; i++)
                v = (v + (ll)i * a[i] % p * e[k - i]) % p;
            assert(v == (ll)k * e[k] % p);
        }
    }
    assert(fpsInv({1}, 3) == Poly({1, 0, 0}) && fpsExp({}, 3) == Poly({1, 0, 0}));
}
