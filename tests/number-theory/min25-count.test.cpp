#include "../prelude.h"
#include "../../code/number-theory/mint.cpp"
#include "../../code/number-theory/min25.cpp"

int main() {
    for (auto [n, pi] : {pair{10000000000LL, 455052511LL},
                         pair{100000000000LL, 4118054813LL}}) {
        ll oracle = (__int128(n) * (n + 1) / 2 - 1) % MOD;
        assert(Min25::triangle(n).v == oracle);
        assert(Min25(n).counts()[0] == pi);
    }
}
