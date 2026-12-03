#include "../prelude.h"
#include "../../code/string/eertree.cpp"

int main() {
    mt19937 rng(16547);
    for (int z = 0; z < 400; z++) {
        Eertree e;
        set<string> seen;
        string s;
        for (int n = rng() % 42; n--; ) {
            s += char('a' + rng() % (1 + z % 4));
            int u = e.add(s.back());
            vector<int> lens;
            for (int l = 0; l < sz(s); l++) {
                string p = s.substr(l);
                if (equal(all(p), p.rbegin())) seen.insert(p), lens.push_back(sz(p));
            }
            vector<int> got;
            for (; e.t[u].len > 0; u = e.t[u].link) got.push_back(e.t[u].len);
            assert(got == lens && sz(seen) == sz(e.t) - 2);
        }
    }
}
