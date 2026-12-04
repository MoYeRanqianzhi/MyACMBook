#include "../prelude.h"

int main() {
    istringstream input("aba\n  red blue\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/string-usage.cpp"
        assert(word == "aba" && line == "  red blue");
        array<int, 26> expected{};
        expected[0] = 2; expected[1] = 1;
        assert(freq == expected && label == "aba:10" && pos == 3 && len == 10);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "aba:10\n");
}
