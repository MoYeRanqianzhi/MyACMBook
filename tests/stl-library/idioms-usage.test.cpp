#include "../prelude.h"

int main() {
    istringstream input("8 -2 8 5\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/idioms-usage.cpp"
        assert((a == vector<int>{8, -2, 8, 5}) && (keys == vector<int>{-2, 5, 8}));
        assert((rank == vector<int>{2, 0, 2, 1}));
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "2 0 2 1 ");
}
