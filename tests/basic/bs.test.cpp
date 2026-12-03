#include "../prelude.h"

ll firstTrue(ll threshold) {
    auto check = [=](ll x) { return x >= threshold; };
#include "../../code/basic/bs.cpp"
    return lo;
}

int main() {
    const ll hi = 1000000000000000000LL;
    for (ll threshold : {0LL, 1LL, hi - 1, hi}) assert(firstTrue(threshold) == threshold);
    mt19937_64 gen(20251030);
    for (int r = 0; r < 2000; r++) {
        ll threshold = gen() % (hi + 1);
        assert(firstTrue(threshold) == threshold);
    }
}
