#include "../prelude.h"
#include "../../code/stl-library/pbds.cpp"
#include "../../code/stl-library/pbds-api.cpp"

int main() {
    istringstream input("5 1 5 3\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/pbds-usage.cpp"
        assert((vector<pii>(s.begin(), s.end()) == vector<pii>{{1,1},{3,3},{5,0},{5,2}}));
        assert(cnt.size() == 3 && cnt[5] == 2 && cnt[1] == 1 && cnt[3] == 1);
        assert(less5 == 2 && second != s.end() && *second == pii(3, 3));
        assert(b.empty() && a.size() == 4);
        for (int x : {5, 5, 3, 1}) { assert(a.top() == x); a.pop(); }
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "3 5");
}
