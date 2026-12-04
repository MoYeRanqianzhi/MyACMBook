#include "../prelude.h"

int main() {
    istringstream input("5 4 3 3\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/list-usage.cpp"
        assert((todo == list<int>{3, 5}) && (done == list<int>{4}));
        assert(it == done.begin() && extra == todo.begin() && removed == 1);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "4 3 5 ");
}
