#include "../prelude.h"

int main() {
    istringstream input("-3 5 1 -1 2\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/heap-algorithm-usage.cpp"
        assert(neg(-1) && !neg(0) && cut == 2 && split && sorted && top == 9);
        assert((a == vector<int>{-3, -1, 1, 2, 5}));
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "2 9");
}
