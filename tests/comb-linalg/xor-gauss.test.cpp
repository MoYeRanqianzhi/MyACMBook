#include "../prelude.h"
#include "../../code/comb-linalg/xor-gauss.cpp"

int main() {
    mt19937 rng(71);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 10, m = rng() % 9;
        vector<bitset<10>> a(n);
        for (auto& v : a)
            v = rng() % (1 << (m + 1));
        auto ok = [&](bitset<10> x) {
            for (auto v : a)
                if (((v & x).count() % 2) != v[m])
                    return false;
            return true;
        };
        int cnt = 0;
        for (int x = 0; x < (1 << m); x++)
            cnt += ok(x);
        auto [r, x] = xorGauss(a, m);
        if (r < 0)
            assert(!cnt);
        else
            assert(cnt == (1 << (m - r)) && ok(x));
    }
}
