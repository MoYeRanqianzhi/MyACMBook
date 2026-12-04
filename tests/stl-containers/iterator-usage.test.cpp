#include "../prelude.h"

int main() {
    istringstream input("8 6 4 2\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/iterator-usage.cpp"
        assert((v == vector<int>{8, 6, 5, 2}));
        assert(mid == v.begin() + 1 && tail == v.end() - 1 && gap == 1);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "8 6 4 2 2 5 6 8 ");
}
