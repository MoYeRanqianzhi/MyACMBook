#include "../prelude.h"
#include "../../code/stl-containers/bitset-api.cpp"

int main() {
    mt19937 g(45);
    bitset<65> wide; wide.set(64);
    try { (void)wide.to_ullong(); assert(false); } catch (const overflow_error&) {}
    try { (void)wide.test(65); assert(false); } catch (const out_of_range&) {}
    for (int n = 0; n < 11; ++n) {
        vector<int> w(n); for (int& x : w) x = g() % 70;
        auto b = reachable(w); set<int> sums;
        for (int mask = 0; mask < (1 << n); ++mask) {
            int sum = 0; for (int i = 0; i < n; ++i) if (mask >> i & 1) sum += w[i];
            if (sum < 64) sums.insert(sum);
        }
        for (int i = 0; i < 64; ++i) assert(b.test(i) == sums.contains(i));
        assert(b.count() == sums.size() && b.any());
        bitset<64> c; c.set(); assert((c.all)() && (b & c) == b);
        assert(((b | c).all)() && (b ^ c) == ~b); c.flip(); assert(c.none());
        c.set(63); assert((c >> 63).to_ullong() == 1 && (c << 64).none());
        c.flip(1); c.reset(63); c[0] = true; assert(c.to_string().substr(62) == "11");
        c.reset(); assert(c.none());
    }
}
