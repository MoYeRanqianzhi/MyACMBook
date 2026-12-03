#include "../prelude.h"
#include "../../code/stl-containers/array-api.cpp"

int main() {
    mt19937 g(55);
    array<int, 0> empty{};
    try { (void)empty.at(0); assert(false); } catch (const out_of_range&) {}
    for (int n = 0; n < 45; ++n) {
        string s(n, '0'); for (char& c : s) c += g() % 10;
        auto a = digitCounts(s); assert(a.size() == 10);
        for (int i = 0; i < 10; ++i) assert(a.at(i) == count(all(s), char('0' + i)));
        assert(a.data()[0] == a.front() && a.back() == a[9]);
        array<int, 10> b; b.fill(INT_MAX); auto old = a;
        a.swap(b); assert(b == old && count(all(a), INT_MAX) == 10);
    }
}
