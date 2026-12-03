#include "../prelude.h"
#include "../../code/ds-adv/rect-area.cpp"

int main() {
    mt19937 rng(94723);
    for (int it = 0; it < 300; ++it) {
        vector<array<int, 4>> s;
        set<pii> grid;
        for (int j = rng() % 15; j--;) {
            int a = rng() % 9 - 4, b = rng() % 9 - 4, c = rng() % 9 - 4,
                d = rng() % 9 - 4;
            if (a > c)
                swap(a, c);
            if (b > d)
                swap(b, d);
            s.push_back({a, b, c, d});
            for (int x = a; x < c; ++x)
                for (int y = b; y < d; ++y)
                    grid.insert({x, y});
        }
        assert(unionArea(s) == ll(grid.size()));
    }
    assert(unionArea({{INT_MIN, 1, INT_MAX, 2}}) == 4294967295LL);
}
