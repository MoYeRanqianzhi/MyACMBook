#include "../prelude.h"

int main() {
    istringstream input("2 7 5\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/adaptors-usage.cpp"
        assert(q.empty() && s.empty());
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "2 5\n7 7\n5 2\n");
}
