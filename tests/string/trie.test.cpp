#include "../prelude.h"
#include "../../code/string/trie.cpp"

mt19937_64 rng(20251030);
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

string randAb(int n) {
    string s(n, 'a');
    for (auto& c : s) c = char('a' + rnd(0, 1));
    return s;
}

int main() {
    for (int r = 0; r < 200; r++) {
        Trie t;
        vector<string> words;
        for (int i = rnd(0, 15); i--;) words.push_back(randAb(rnd(0, 4))), t.insert(words.back());
        for (int q = 0; q < 20; q++) {
            string p = randAb(rnd(0, 4));
            int c = 0, pre = 0;
            for (auto& w : words) c += w == p, pre += w.compare(0, p.size(), p) == 0 && w.size() >= p.size();
            assert(t.count(p) == c && t.prefix(p) == pre);
        }
    }
}
