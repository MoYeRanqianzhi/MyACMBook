#include "../prelude.h"

int main() {
    istringstream input("3 0 2 3\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/reorder-usage.cpp"
        assert((v == vector<int>{3, 2}) && ways == 2 && !hasPrev);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "2 3 2");
}
