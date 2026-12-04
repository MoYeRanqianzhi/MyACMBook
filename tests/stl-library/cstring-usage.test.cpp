#include "../prelude.h"

int main() {
    istringstream input("ID:A9b2\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/cstring-usage.cpp"
        assert(n == 7 && string(copy) == "ID:A9b2" && digits == 2);
        assert(identical && string(backup) == "ID:A9b2" && backup[31] == 0);
        assert(part == backup + 2);
        assert(string(s) == "a9b2" && sep == s + 2);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "ID:A9b2 a9b2 2");
}
