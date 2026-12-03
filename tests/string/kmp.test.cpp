#include "../prelude.h"
#include "../../code/string/kmp.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

string randAb(int n) {
    string s(n, 'a');
    for (auto& c : s) c = char('a' + rnd(0, 1));
    return s;
}

int main() {
    for (int r = 0; r < 200; r++) {
        string s = randAb(rnd(0, 30)), p = randAb(rnd(1, 4));
        vector<int> want;
        for (int i = 0; i + (int)p.size() <= (int)s.size(); i++)
            if (s.compare(i, p.size(), p) == 0) want.push_back(i);
        assert(kmpFind(s, p) == want);
        auto pi = prefixFunction(s);
        for (int i = 0; i < (int)s.size(); i++) {
            int best = 0;
            for (int len = 1; len <= i; len++)
                if (s.compare(0, len, s, i - len + 1, len) == 0) best = len;
            assert(pi[i] == best);
        }
    }
    assert(kmpFind("aaa", "").empty());
}
