#include "../prelude.h"
#include "../../code/string/double-hash.cpp"

int main() {
    mt19937 rng(59147);
    for (int t = 0; t < 200; t++) {
        string s(rng() % 28, '\0');
        for (char& c : s) c = char(rng());
        DoubleHash h(s);
        for (int l = 0; l <= sz(s); l++) {
            array<int, 2> want{};
            for (int r = l; ; r++) {
                assert(h.get(l, r) == want);
                if (r == sz(s)) break;
                for (int k = 0; k < 2; k++)
                    want[k] = (ll(want[k]) * DoubleHash::bases()[k]
                             + (unsigned char)s[r]) % DoubleHash::mod[k];
            }
        }
    }
}
