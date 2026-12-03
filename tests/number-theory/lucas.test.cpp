#include "../prelude.h"
#include "../../code/number-theory/qpow.cpp"
#include "../../code/number-theory/exgcd.cpp"
#include "../../code/number-theory/trial-factor.cpp"
#include "../../code/number-theory/lucas.cpp"

int main() {
    mt19937 rng(171);
    for (int m = 1; m <= 90; m++) {
        vector<int> row(93);
        row[0] = 1 % m;
        for (int n = 0; n < 90; n++) {
            int k = rng() % (n + 3);
            assert(exLucas(n, k, m) == row[k]);
            if (m > 1 && trialFactor(m) == vector<pair<ll, int>>{{m, 1}})
                assert(lucas(n, k, m) == row[k]);
            for (int j = n + 1; j; j--)
                row[j] = (row[j] + row[j - 1]) % m;
        }
    }
    assert(exLucas(LLONG_MAX, 1, 72) == LLONG_MAX % 72);
}
