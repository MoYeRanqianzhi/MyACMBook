#include "../prelude.h"

int main() {
    istringstream input("-1 2 2 0 2\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/find-usage.cpp"
        assert((v == vector<int>{-1, 2, 2, 0, 2}) && (pat == vector<int>{2, 2}));
        assert(pos(1) && !pos(0) && hit == v.begin() + 1 && first == hit);
        assert(cnt == 3 && positives == 3 && !every && some && !none);
        assert(!match && earlier);
        assert(same == hit && start == hit && lo == v.begin() && hi == v.end() - 1);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "-1 2");
}
