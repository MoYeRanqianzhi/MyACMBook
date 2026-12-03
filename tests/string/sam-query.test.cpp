#include "../prelude.h"
#include "../../code/string/sam.cpp"
#include "../../code/string/sam-query.cpp"

int main() {
    mt19937 rng(9162);
    for (int z = 0; z < 600; z++) {
        string s(rng() % 25, 'a'), b(rng() % 25, 'a');
        for (char& c : s) c += rng() % 3;
        for (char& c : b) c += rng() % 4;
        SAM a;
        for (char ch : s) a.extend(ch - 'a');
        auto cnt = samCounts(a, s);
        map<string, int> want;
        for (int i = 0; i < sz(s); i++)
            for (int k = 1; i + k <= sz(s); k++) want[s.substr(i, k)]++;
        int best = 0;
        for (auto& [p, times] : want) {
            int u = 0;
            for (char ch : p) u = a.t[u].nx[ch - 'a'];
            assert(cnt[u] == times);
            if (b.find(p) != string::npos) best = max(best, sz(p));
        }
        assert(samLcs(a, b) == best);
    }
}
