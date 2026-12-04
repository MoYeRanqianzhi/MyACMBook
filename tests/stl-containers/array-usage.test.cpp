#include "../prelude.h"

int main() {
    istringstream input("2147483647 -2147483648 4\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/array-usage.cpp"
        assert((original == array<int, 3>{INT_MAX, INT_MIN, 4}));
        assert((b == array<int, 3>{INT_MIN, 4, INT_MAX}));
        assert((a == array<int, 3>{INT_MIN, -1, -1}) && span == 4294967295LL);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "-2147483648 4 2147483647 ");
}
