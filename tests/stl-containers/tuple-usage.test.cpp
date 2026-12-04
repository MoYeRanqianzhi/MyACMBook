#include "../prelude.h"

int main() {
    istringstream input("2 0 1 4 1 2\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/tuple-usage.cpp"
        assert((points == vector<pii>{{1, 2}, {1, 4}, {2, 0}}));
        assert(x == 1 && y == 2 && u == 2 && v == 0 && !before && id == 0);
        assert(record == make_tuple(1, 2, 7));
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "1,2 1,4 2,0 ");
}
