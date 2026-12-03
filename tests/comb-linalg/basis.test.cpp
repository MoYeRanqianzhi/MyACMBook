#include "../prelude.h"
#include "../../code/comb-linalg/basis.cpp"

int main() {
    mt19937_64 rng(714);
    for (int t = 0; t < 200; t++) {
        Basis b;
        set<ull> v{0};
        int n = rng() % 10;
        for (int i = 0; i < n; i++) {
            ull x = t % 2 ? rng() % 32 : rng();
            bool fresh = !v.count(x);
            assert(b.insert(x) == fresh);
            auto next = v;
            for (auto y : v)
                next.insert(y ^ x);
            v = next;
        }
        ull a = rng(), mx = 0;
        for (auto y : v) {
            assert(!b.reduce(y));
            mx = max(mx, a ^ y);
        }
        assert(b.maximum(a) == mx && (b.reduce(a) == 0) == v.count(a));
    }
}
