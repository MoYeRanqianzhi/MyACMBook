#include "../prelude.h"
#include "../../code/ds-adv/fhq.cpp"

int main() {
    mt19937 rng(94723);
    Treap t;
    t.gen.seed(4);
    multiset<int> s;
    for (int i = 0; i < 2000; ++i) {
        int x = i % 11 ? int(rng() % 13) - 6 : (i % 2 ? INT_MIN : INT_MAX);
        if (rng() % 2)
            t.add(x), s.insert(x);
        else {
            auto it = s.find(x);
            assert(t.erase(x) == (it != s.end()));
            if (it != s.end())
                s.erase(it);
        }
        int k = 0;
        for (int y : s)
            assert(t.kth(++k) == y);
        assert(!t.kth(0) && !t.kth(k + 1));
    }
}
