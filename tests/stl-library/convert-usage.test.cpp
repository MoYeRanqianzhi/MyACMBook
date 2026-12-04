#include "../prelude.h"

int main() {
    istringstream input("4000000000,-2\n1fkg\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/convert-usage.cpp"
        assert(line == "4000000000,-2" && fields.str() == line && fields.eof());
        assert(field == "-2" && (ids == vector<ll>{4000000000LL, -2}));
        assert(token == "1fkg" && pos == 2 && value == 31 && unit == "kg");
        assert(label.str() == "31:kg");
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "31:kg 4000000000");
}
