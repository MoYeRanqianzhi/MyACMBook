#include "../prelude.h"

int main() {
    istringstream input("3 1 4\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/deque-usage.cpp"
        assert((q == deque<int>{3, 9, 4}));
        assert(first == 9 && last == 6);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "3 9 4 ");
}
