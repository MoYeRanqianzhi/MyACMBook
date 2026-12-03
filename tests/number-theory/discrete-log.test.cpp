#include "../prelude.h"
#include "../../code/number-theory/exgcd.cpp"
#include "../../code/number-theory/discrete-log.cpp"

int main() {
    mt19937 rng(231);
    for (int m = 1; m <= 48; m++)
        for (int a = 0; a <= m; a++) {
            vector<int> first(m, -1);
            ll x = 1 % m;
            for (int i = 0; first[x] == -1; i++, x = x * a % m)
                first[x] = i;
            for (int b = 0; b < m; b++)
                assert(discreteLog(a - (ll)(rng() % 4) * m, b, m) == first[b]);
        }
}
