#include "../prelude.h"

int main() {
    istringstream input("7 2 4\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/array-usage.cpp"
        assert((original == array<int, 3>{7, 2, 4}));
        assert((b == array<int, 3>{2, 4, 7}));
        assert((a == array<int, 3>{5, -1, -1}) && span == 5);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "2 4 7 ");
}
