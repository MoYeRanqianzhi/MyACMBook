#include "../prelude.h"

int main() {
    istringstream input("4 1 4\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/map-usage.cpp"
        assert((mp == map<int, int>{{1, 1}, {4, 2}}));
        assert((rows == multimap<int, int>{{1, 1}, {4, 0}, {4, 2}}));
        assert(!has && l == next(rows.begin()) && r == rows.end());
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "1:1 4:2 0 2 ");
}
