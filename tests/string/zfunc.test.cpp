#include "../prelude.h"
#include "../../code/string/zfunc.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

string randAb(int n) {
    string s(n, 'a');
    for (auto& c : s) c = char('a' + rnd(0, 1));
    return s;
}

int main() {
    for (int r = 0; r < 200; r++) {
        string s = randAb(rnd(0, 60));
        auto z = zFunction(s);
        assert(z.size() == s.size());
        for (size_t i = 0; i < s.size(); i++) {
            size_t len = 0;
            while (i + len < s.size() && s[len] == s[i + len]) len++;
            assert(z[i] == len);
        }
    }
}
