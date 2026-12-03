#include "../prelude.h"
#include "../../code/stl-containers/tuple-api.cpp"

int main() {
    mt19937 g(49);
    for (int round = 0; round < 300; ++round) {
        vector<int> a(3), b(3);
        for (auto p : {&a, &b}) for (int& x : *p) x = int(g() % 7) - 3;
        if (!round) a = {INT_MAX, INT_MIN, 0};
        auto t = make_tuple(a[0], a[1], a[2]); auto u = tuple{b[0], b[1], b[2]};
        auto p = firstCell(t, u); auto v = min(a, b);
        assert(p == make_pair(v[0], v[1]) && p.first == v[0] && p.second == v[1]);
        int x, y, z; tie(x, y) = p; assert(x == v[0] && y == v[1]);
        tie(x, ignore, z) = t; assert(x == a[0] && z == a[2]);
        get<1>(t) = 11; assert(get<1>(t) == 11);
    }
}
