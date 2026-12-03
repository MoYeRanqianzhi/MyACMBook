#include "../prelude.h"
#include "../../code/ds-adv/leftist.cpp"

int main() {
    mt19937 rng(94723);
    Leftist t;
    vector<int> h(8);
    vector<multiset<ll>> s(8);
    for (int j = 0; j < 2000; ++j) {
        int i = rng() % 8, k = rng() % 8, op = rng() % 3;
        if (op == 0) {
            ll x = j % 10 ? ll(rng() % 15) : LLONG_MIN;
            h[i] = t.join(h[i], t.single(x));
            s[i].insert(x);
        }
        if (op == 1 && i != k) {
            h[i] = t.join(h[i], h[k]);
            h[k] = 0;
            s[i].merge(s[k]);
        }
        if (op == 2 && h[i]) {
            assert(t.t[h[i]].key == *s[i].begin());
            h[i] = t.pop(h[i]);
            s[i].erase(s[i].begin());
        }
        assert(bool(h[i]) == !s[i].empty());
    }
}
