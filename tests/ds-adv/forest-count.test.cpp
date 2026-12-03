#include "../prelude.h"
#include "../../code/ds-adv/forest-count.cpp"

int main() {
    mt19937 rng(94723);
    CountForest t;
    int wide = t.add(0, INT_MIN, INT_MAX, INT_MIN);
    wide = t.add(wide, INT_MIN, INT_MAX, INT_MAX-1);
    auto [negative, positive] = t.split(wide, INT_MIN, INT_MAX, 0);
    assert(t.t[negative].sum == 1 && t.t[positive].sum == 1);
    int root = 0;
    vector<int> a(31);
    for (int j = 0; j < 1000; ++j) {
        int x = rng() % 31;
        root = t.add(root, 0, 31, x);
        ++a[x];
        int k = rng() % 32;
        auto [l, r] = t.split(root, 0, 31, k);
        assert(t.t[l].sum == accumulate(a.begin(), a.begin() + k, 0));
        assert(t.t[r].sum == accumulate(a.begin() + k, a.end(), 0));
        root = t.join(l, r);
    }
    for (int k = 0; k < 31; ++k) {
        auto [l, r] = t.split(root, 0, 31, k + 1);
        assert(t.t[l].sum == a[k]);
        root = r;
    }
    assert(root == 0);
}
