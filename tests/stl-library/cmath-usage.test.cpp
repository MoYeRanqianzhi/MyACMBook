#include "../prelude.h"

int main() {
    istringstream input("-2.5 9223372030926249000\n");
    ostringstream output;
    auto* oldIn = cin.rdbuf(input.rdbuf());
    auto* oldOut = cout.rdbuf(output.rdbuf());
    {
#include "../../code/stl-library/cmath-usage.cpp"
        assert(x == -2.5L && n == 9223372030926249000LL);
        assert(down == -3 && up == -2 && near == -3 && cut == -2 && r == 3037000498LL);
        assert(angle > numbers::pi_v<long double> / 2 && angle < numbers::pi_v<long double>);
        assert(fabsl(deg - 122.005383208L) < 1e-8L && fabsl(y - 4) < 1e-12L);
        assert(p == 0.001L && fabsl(hit - (1 - pow(1 - p, 10))) < 1e-14L);
        assert(fabsl(len * len - 22.25L) < 1e-12L);
    }
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    assert(output.str() == "-3 -2 3037000498");
}
