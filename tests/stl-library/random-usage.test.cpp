#include "../prelude.h"

int main() {
    istringstream input("42\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/random-usage.cpp"
        assert(seed == 42 && t0 <= t1 && ms == duration_cast<milliseconds>(t1 - t0));
        mt19937 replay(42);
        vector<int> ref = {0, 1, 2, 3, 4}; shuffle(all(ref), replay);
        assert(id == ref && is_permutation(all(id), vector<int>{0, 1, 2, 3, 4}.begin()));
        assert(die == uniform_int_distribution<int>(1, 6)(replay) && 1 <= die && die <= 6);
        assert(u == uniform_real_distribution<double>(0, 1)(replay) && 0 <= u && u < 1);
        assert(rng == replay);
        assert(output.str() == to_string(ref.front()) + " " + to_string(die));
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
}
