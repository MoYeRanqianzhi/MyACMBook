#include "../prelude.h"
#include "../../code/stl-containers/chash.cpp"

int main() {
    istringstream input("4\n7 4000000000 7 3\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/unordered-usage.cpp"
        assert(n == 4 && seen.size() == 3 && freq.size() == 3);
        assert(seen.contains(7) && seen.contains(4000000000LL) && seen.contains(3));
        assert(it != freq.end() && it->first == 7 && it->second == 2);
        assert(freq.at(4000000000LL) == 1 && freq.at(3) == 1);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "7 4000000000 3 2");
}
