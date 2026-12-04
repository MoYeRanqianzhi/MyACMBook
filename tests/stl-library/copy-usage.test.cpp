#include "../prelude.h"

int main() {
    istringstream input("");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/copy-usage.cpp"
        assert((a == vector<int>{1, 2, 2, 4}) && (b == vector<int>{2, 3}));
        assert((merged == vector<int>{1, 2, 2, 2, 3, 4}) && (both == vector<int>{2}));
        assert((either == vector<int>{1, 2, 2, 3, 4}) && (only == vector<int>{1, 2, 4}));
        assert((picked == vector<int>{10, 10}) && peak == 10 && capped == 8);
        assert((dst == vector<int>{0, 2, 10, 10, 8}));
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "0 2 10 10 8 ");
}
