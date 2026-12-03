#include "../prelude.h"
#include "../../code/number-theory/mint.cpp"
#include "../../code/comb-linalg/gauss.cpp"

// 小整数矩阵：以非零子式给出与消元独立的精确秩。
int rankByMinors(const vector<vector<int>>& a, int n, int m) {
    int r = 0;
    for (int rows = 1; rows < (1 << n); rows++)
        for (int cols = 1; cols < (1 << m); cols++) {
            vector<int> I, J;
            for (int i = 0; i < n; i++)
                if (rows >> i & 1)
                    I.push_back(i);
            for (int j = 0; j < m; j++)
                if (cols >> j & 1)
                    J.push_back(j);
            if (I.size() != J.size() || sz(I) <= r)
                continue;
            ll d = 0;
            do {
                int v = 1;
                for (int i = 0; i < sz(I); i++) {
                    v *= a[I[i]][J[i]];
                    for (int j = 0; j < i; j++)
                        if (J[j] > J[i])
                            v = -v;
                }
                d += v;
            } while (next_permutation(all(J)));
            if (d)
                r = sz(I);
        }
    return r;
}
int main() {
    mt19937 rng(91);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 4, m = rng() % 4;
        vector a(n, vector<int>(m + 1));
        vector b(n, vector<double>(m + 1));
        using F = ModInt<3>;
        vector c(n, vector<F>(m + 1));
        for (int i = 0; i < n; i++)
            for (int j = 0; j <= m; j++)
                b[i][j] = a[i][j] = (int)(rng() % 7) - 3, c[i][j] = a[i][j];
        auto [r, x] = gauss(b, m);
        int rank = rankByMinors(a, n, m);
        assert(r == (rank == rankByMinors(a, n, m + 1) ? rank : -1));
        if (r >= 0)
            for (auto& row : b)
                assert(abs(inner_product(all(x), row.begin(), 0.) - row[m]) < 1e-7);
        auto [h, y] = gauss(c, m);
        int count = 0, lim = 1;
        for (int i = 0; i < m; i++)
            lim *= 3;
        for (int i = 0; i < lim; i++) {
            int z = i;
            vector<F> v(m);
            for (F& w : v)
                w = z % 3, z /= 3;
            bool ok = true;
            for (auto& row : c)
                ok &= inner_product(all(v), row.begin(), F(0)) == row[m];
            count += ok;
        }
        if (h < 0)
            assert(count == 0);
        else {
            int num = 1;
            for (int i = h; i < m; i++)
                num *= 3;
            assert(num == count);
            for (auto& row : c)
                assert(inner_product(all(y), row.begin(), F(0)) == row[m]);
        }
    }
}
