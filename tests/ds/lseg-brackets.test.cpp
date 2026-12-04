#include "../prelude.h"
#include "../../code/ds/lseg-brackets.cpp"

#include "../../build/tests/lazy-seg-body.h"

int main() {
    mt19937 rng(13106);
    for (int rep = 0; rep < 200; ++rep) {
        int n = 1 + rng() % 18;
        string s(n, '('); LazySeg t(vector<Info>(n, bracket('(')));
        for (int q = 0; q < 100; ++q) {
            int i = rng() % n;
            s[i] = s[i] == '(' ? ')' : '('; t.modify(i, bracket(s[i]));
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) swap(l, r);
            int bal = 0, low = 0;
            for (int j = l; j < r; ++j) { bal += s[j] == '(' ? 1 : -1; low = min(low, bal); }
            Info a = t.query(l, r); assert(a.sum == bal && a.low == low);
        }
    }
}
