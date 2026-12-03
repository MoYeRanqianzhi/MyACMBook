#include "../prelude.h"
#include "../../code/comb-linalg/mat.cpp"

int main() {
    mt19937 gen(20251030);
    for (int r = 0; r < 200; r++) {
        int n = gen() % 6, k = gen() % 15;
        Mat a(n);
        for (auto& row : a.a)
            for (ll& x : row) x = gen() % MOD;
        Mat power = mpow(a, k);
        assert(power.n == n);
        for (int j = 0; j < n; j++) {
            // 每次只乘一个向量，从单位阵的第 j 列出发。
            vector<ll> v(n);
            v[j] = 1;
            for (int iter = 0; iter < k; iter++) {
                vector<ll> next(n);
                for (int x = 0; x < n; x++)
                    for (int y = 0; y < n; y++) next[x] = (next[x] + a.a[x][y] * v[y]) % MOD;
                v.swap(next);
            }
            for (int i = 0; i < n; i++) assert(power.a[i][j] == v[i]);
        }
    }
}
