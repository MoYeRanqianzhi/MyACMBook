#include "../prelude.h"

int main() {
    istringstream input("1099511627784\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/bit-usage.cpp"
        assert(mask == (1ULL << 40) + 8 && ones == 2 && width == 41);
        assert(low == 3 && highZeros == 23 && !power && floorPower == (1ULL << 40));
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "3 40 2 2");
}
