#include "../prelude.h"
#include "../../code/number-theory/mint.cpp"
#include "../../code/poly/recurrence.cpp"

int main() {
    mt19937 rng(818);
    for (int t = 0; t < 200; t++) {
        int k = 1 + rng() % 8;
        vector<Mint> c(k), s(k);
        for (auto& x : c)
            x = rng() % 17;
        for (auto& x : s)
            x = rng() % 17;
        if (t % 8 == 0)
            fill(all(s), 0);
        while (sz(s) < 100) {
            Mint v = 0;
            for (int j = 1; j <= k; j++)
                v += c[j - 1] * s[sz(s) - j];
            s.push_back(v);
        }
        vector<Mint> prefix(s.begin(), s.begin() + 2 * k);
        auto r = bm(prefix);
        assert(sz(r) <= k);
        for (int i = sz(r); i < 100; i++) {
            Mint v = 0;
            for (int j = 1; j <= sz(r); j++)
                v += r[j - 1] * s[i - j];
            assert(v == s[i]);
        }
        assert(linearTerm(prefix, r, 99) == s[99] &&
               linearTerm({s.begin(), s.begin() + k}, c, 80) == s[80]);
    }
    assert(bm({}).empty() && linearTerm({}, {}, LLONG_MAX) == 0);
    assert(linearTerm({1}, {2}, LLONG_MAX) == Mint(2).pow(LLONG_MAX));
}
