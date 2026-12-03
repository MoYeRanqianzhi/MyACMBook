#include "../prelude.h"
#include "../../code/string/sam.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

string randAb(int n) {
    string s(n, 'a');
    for (auto& c : s) c = char('a' + rnd(0, 1));
    return s;
}

int main() {
    for (int r = 0; r < 200; r++) {
        string s = randAb(rnd(0, 25));
        SAM sam;
        for (char c : s) sam.extend(c - 'a');
        ll distinct = 0;
        for (size_t i = 1; i < sam.t.size(); i++) distinct += sam.t[i].len - sam.t[sam.t[i].link].len;
        set<string> subs;
        for (size_t i = 0; i < s.size(); i++)
            for (size_t j = i; j < s.size(); j++) subs.insert(s.substr(i, j - i + 1));
        assert(distinct == (ll)subs.size());
        for (int q = 0; q < 20; q++) {
            string p = randAb(rnd(1, 5));
            int u = 0;
            for (char c : p)
                if (u != -1) u = sam.t[u].nx[c - 'a'] ? sam.t[u].nx[c - 'a'] : -1;
            assert((u != -1) == (s.find(p) != string::npos));
        }
    }
}
