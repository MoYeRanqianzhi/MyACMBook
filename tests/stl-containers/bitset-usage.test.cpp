#include "../prelude.h"

int main() {
    istringstream input("10000001\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/bitset-usage.cpp"
        assert(bits == "10000001" && mask.to_ulong() == 129);
        assert(seen.to_ulong() == 137 && found && shifted.to_ulong() == 18);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "00010010 3");
}
