#include "../prelude.h"

int main() {
    const tuple<int, int, int, string> cases[] = {
        {2, 1, 3, "2 1 2 2"}, {0, 0, 0, "1 0 0"},
        {3, 3, 3, "4 2 0 0"}, {8, 5, 5, "7 0 0"},
    };
    for (const auto& [query, left, right, printed] : cases) {
        istringstream input("4 2 2 1 7 " + to_string(query));
        ostringstream output;
        auto* oldIn = cin.rdbuf(input.rdbuf());
        auto* oldOut = cout.rdbuf(output.rdbuf());
        {
#include "../../code/stl-library/bounds-usage.cpp"
            assert((v == vector<int>{1, 2, 2, 4, 7}) && x == query);
            assert(i == left && j == right && exists == (left != right));
            assert(l == v.begin() + i && r == v.begin() + j);
        }
        cin.rdbuf(oldIn);
        cout.rdbuf(oldOut);
        assert(output.str() == printed);
    }
}
