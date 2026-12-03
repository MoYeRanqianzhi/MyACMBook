#include "../prelude.h"
#include "../../code/comb-linalg/sequences.cpp"

int main() {
    mt19937 rng(912);
    for (int t = 0; t < 10; t++) {
        int p = t ? 1 + rng() % 500 : 1;
        Counts s(8, p);
        for (int n = 0; n <= 8; n++) {
            vector<int> cyc(n + 1), grp(n + 1), ch(n + 1), a(n);
            int der = 0, cat = 0, part = 0;
            iota(all(a), 0);
            do {
                vector<bool> used(n);
                int c = 0;
                bool fixed = false;
                for (int i = 0; i < n; i++) {
                    fixed |= a[i] == i;
                    if (!used[i]) {
                        ++c;
                        for (int j = i; !used[j]; j = a[j])
                            used[j] = true;
                    }
                }
                ++cyc[c];
                der += !fixed;
            } while (next_permutation(all(a)));
            auto blocks = [&](auto&& self, int i, int k) -> void {
                if (i == n) {
                    ++grp[k];
                    return;
                }
                for (int j = 0; j <= k; j++)
                    self(self, i + 1, k + (j == k));
            };
            blocks(blocks, 0, 0);
            for (int mask = 0; mask < (1 << n); mask++)
                ++ch[popcount((unsigned)mask)];
            for (int mask = 0; mask < (1 << (2 * n)); mask++) {
                int d = 0;
                bool ok = true;
                for (int i = 0; i < 2 * n; i++) {
                    d += (mask >> i & 1) ? 1 : -1;
                    ok &= d >= 0;
                }
                cat += ok && !d;
            }
            auto parts = [&](auto&& self, int left, int lo) -> void {
                if (!left)
                    ++part;
                for (int j = lo; j <= left; j++)
                    self(self, left - j, j);
            };
            parts(parts, n, 1);
            assert(s.cat[n] == cat % p && s.part[n] == part % p && s.der[n] == der % p);
            assert(s.bell[n] == accumulate(all(grp), 0) % p);
            for (int k = 0; k <= n; k++)
                assert(s.choose[n][k] == ch[k] % p && s.cycle[n][k] == cyc[k] % p &&
                       s.group[n][k] == grp[k] % p);
        }
        vector<ll> f(9), g(9);
        for (int i = 0; i <= 8; i++) {
            f[i] = rng() % p;
            for (int j = 0; j <= i; j++)
                g[i] += s.choose[i][j] * f[j];
            ll v = 0;
            for (int j = 0; j <= i; j++)
                v += ((i - j) % 2 ? -1 : 1) * s.choose[i][j] * g[j];
            assert((v % p + p) % p == f[i]);
        }
    }
}
