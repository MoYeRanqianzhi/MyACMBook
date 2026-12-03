#include "../prelude.h"
#include "../../code/number-theory/mint.cpp"
#include "../../code/poly/fwt.cpp"

int main() {
    mt19937 rng(321);
    for (int t = 0; t < 120; t++) {
        int n = 1 << (rng() % 7);
        vector<Mint> a(n), b(n);
        for (auto& x : a)
            x = rng();
        for (auto& x : b)
            x = rng();
        for (auto op : {BitOp::Or, BitOp::And, BitOp::Xor}) {
            vector<Mint> w(n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    w[op == BitOp::Or    ? (i | j)
                      : op == BitOp::And ? (i & j)
                                         : (i ^ j)] += a[i] * b[j];
            assert(bitProduct(a, b, op) == w);
            auto v = a;
            fwt(v, op, false);
            fwt(v, op, true);
            assert(v == a);
        }
    }
}
