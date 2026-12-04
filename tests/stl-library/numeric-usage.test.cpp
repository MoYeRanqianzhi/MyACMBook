#include "../prelude.h"

int main() {
    istringstream input("6 9 -2\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/numeric-usage.cpp"
        assert((v == vector<ll>{6, 9, -2}) && sum == 13 && (id == vector<int>{0, 1, 2}));
        assert((p == vector<ll>{0, 6, 15, 13}) && (delta == vector<ll>{6, 3, -11}));
        assert(dot == 5 && divisor == 3 && multiple == 18);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "13 7");
}
