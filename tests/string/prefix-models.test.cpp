#include "../prelude.h"
#include "../../code/string/kmp.cpp"

int main() {
    mt19937 rng(93815);
    for (int z = 0; z < 500; z++) {
        string s(1 + rng() % 45, 'a');
        for (char& c : s) c += rng() % 3;
        int n = sz(s);
        auto pi = prefixFunction(s);
        vector<int> cnt(n + 1, 1);
        for (int k = n; k > 0; k--) cnt[pi[k - 1]] += cnt[k];
        for (int k = 1; k <= n; k++) {
            int want = 0;
            for (int i = 0; i + k <= n; i++) want += s.compare(i, k, s, 0, k) == 0;
            assert(want == cnt[k]);
        }
        assert(cnt[0] == n + 1);
        int p = 1;
        while (s.compare(p, n - p, s, 0, n - p) != 0) p++;
        assert(p == n - pi.back());
    }
}
