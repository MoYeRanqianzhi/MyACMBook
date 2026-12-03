#include "../prelude.h"
#include "../../code/number-theory/qpow.cpp"
#include "../../code/number-theory/trial-factor.cpp"
#include "../../code/number-theory/order.cpp"

int main() {
    mt19937 rng(53);
    for (int t = 0; t < 150; t++) {
        int m = 2 + rng() % 100, cnt = 0, root = -1;
        for (int i = 1; i < m; i++)
            cnt += gcd(i, m) == 1;
        assert(eulerPhi(m) == cnt);
        for (int a = 1; a < m; a++)
            if (gcd(a, m) == 1) {
                int v = a, k = 1;
                while (v != 1)
                    v = v * a % m, ++k;
                assert(order(a, m) == k);
                if (root == -1 && k == cnt)
                    root = a;
            }
        assert(primitiveRoot(m) == root);
    }
}
