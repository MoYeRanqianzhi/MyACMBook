#include "../prelude.h"

int main() {
    istringstream input("3 8 3 7\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/sort-usage.cpp"
        assert((id == vector<int>{1, 3, 0, 2}));
        assert(mid == values.begin() + 2 && *mid == 7);
        assert(best[0] == 8 && best[1] == 7);
        assert(is_permutation(all(best), score.begin()));
        assert((score == vector<int>{3, 8, 3, 7}));
        assert(is_permutation(all(values), score.begin()));
        for (int a : id) for (int b : id)
            assert(better(a, b) == (score[a] > score[b] || (score[a] == score[b] && a < b)));
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "1 3 0 2 \n8 7 7");
}
