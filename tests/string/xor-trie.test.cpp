#include "../prelude.h"
#include "../../code/string/xor-trie.cpp"

int main() {
    mt19937 rng(8124);
    XorTrie t;
    vector<uint32_t> a{0, 0, UINT32_MAX, uint32_t(1) << 31};
    for (int i = 0; i < 500; i++) a.push_back(rng());
    for (int i = 0; i < sz(a); i++) {
        t.insert(a[i]);
        for (uint32_t x : {uint32_t(0), UINT32_MAX, uint32_t(rng())}) {
            uint32_t want = 0;
            for (int j = 0; j <= i; j++) want = max(want, x ^ a[j]);
            assert(t.maxXor(x) == want);
        }
    }
}
