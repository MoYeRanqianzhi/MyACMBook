#include "../prelude.h"

struct NeighborCase {
    string input, printed;
    set<int> keys;
    multiset<int> rest;
};

int main() {
    const NeighborCase cases[] = {
        {"8 5 2 5\n", "2 5 8 8\n2 5 8\n", {2, 5, 8}, {2, 5, 8}},
        {"", "", {}, {}}, {"1", "1 1\n1 ", {1}, {1}},
        {"7", "7 7\n7 7\n", {7}, {7}}, {"5", "5 5\n5 ", {5}, {}},
    };
    for (const auto& tc : cases) {
        istringstream input(tc.input);
        ostringstream output;
        auto* oldIn = cin.rdbuf(input.rdbuf());
        auto* oldOut = cout.rdbuf(output.rdbuf());
        {
#include "../../code/stl-containers/set-usage.cpp"
            assert(s == tc.keys && bag == tc.rest && key == 5);
            auto a = find_if(all(s), [](int x) { return x >= 5; });
            auto b = find_if(all(s), [](int x) { return x > 5; });
            assert(it == a && hi == b);
        }
        cin.rdbuf(oldIn);
        cout.rdbuf(oldOut);
        assert(output.str() == tc.printed);
    }
}
