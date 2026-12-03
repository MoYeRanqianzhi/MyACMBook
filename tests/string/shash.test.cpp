#include "../prelude.h"
#include "../../code/string/shash.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

string randAb(int n) {
    string s(n, 'a');
    for (auto& c : s) c = char('a' + rnd(0, 1));
    return s;
}

int main() {
    for (int r = 0; r < 200; r++) {
        string s = randAb(rnd(0, 30));
        StrHash h(s);
        int n = s.size();
        for (int q = 0; q < 50; q++) {
            int len = rnd(0, n), a = rnd(0, n - len), b = rnd(0, n - len);
            assert((h.get(a, a + len) == h.get(b, b + len)) == (s.substr(a, len) == s.substr(b, len)));
        }
    }
}
