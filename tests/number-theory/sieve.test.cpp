#include "../prelude.h"
#include "../../code/number-theory/sieve.cpp"

int main() {
    sieve(0);
    assert(minp == vector<int>{0} && primes.empty() && phi == vector<int>{0});
    const int N = 3000;
    sieve(N);
    vector<int> want;
    for (int i = 2; i <= N; i++) {
        int d = 2;
        while (i % d) d++;
        assert(minp[i] == d);
        if (d == i) want.push_back(i);
        int cnt = 0;
        for (int j = 1; j <= i; j++) cnt += gcd(i, j) == 1;
        assert(phi[i] == cnt);
    }
    assert(primes == want && phi[1] == 1);
}
