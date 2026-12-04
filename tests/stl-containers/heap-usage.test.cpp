#include "../prelude.h"

int main() {
    istringstream input("4 3\n0 1 9\n0 2 2\n2 1 3\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-containers/heap-usage.cpp"
        assert(n == 4 && m == 3 && pq.empty());
        assert((g == vector<vector<pii>>{{{1,9},{2,2}}, {}, {{1,3}}, {}}));
        assert((dist == vector<ll>{0, 5, 2, LINF}));
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "0 5 2 -1 ");
}
