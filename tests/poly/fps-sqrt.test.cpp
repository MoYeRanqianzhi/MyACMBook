#include "../prelude.h"
#include "../../code/poly/ntt.cpp"
#include "../../code/poly/fps-core.cpp"
#include "../../code/poly/fps-sqrt.cpp"

int main() {
    mt19937 rng(134);
    int p = NTT_MOD;
    assert(!fpsSqrt({3}, 1) && !fpsSqrt({0, 1}, 3));
    assert(fpsSqrt({}, 4) == Poly(4) && fpsSqrt({}, 0) == Poly{});
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 40, shift = rng() % n;
        Poly a(n), s(n);
        for (int i = shift; i < n; i++)
            a[i] = rng() % p;
        auto square = [&](const Poly& f) {
            Poly v(n);
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n - i; j++)
                    v[i + j] = (v[i + j] + (ll)f[i] * f[j]) % p;
            }
            return v;
        };
        s = square(a);
        auto r = fpsSqrt(s, n);
        assert(r && square(*r) == s);
        int z = 1 + rng() % (p - 1);
        int c = fieldRoot(z);
        if (c < 0)
            assert(nttPow(z, (p - 1) / 2) == p - 1);
        else
            assert((ll)c * c % p == z);
    }
}
