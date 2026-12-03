#include "../prelude.h"
#include "../../code/ds/st.cpp"
#include "../../code/string/suffix-array.cpp"

void check(const string& s) {
    SuffixArray a(s);
    int n = sz(s);
    vector<int> want(n);
    iota(all(want), 0);
    sort(all(want), [&](int i, int j) { return s.substr(i) < s.substr(j); });
    assert(a.sa == want && sz(a.rk) == n && sz(a.height) == n);
    set<string> subs;
    ll count = 0;
    SparseTable<int> st(a.height);
    for (int k = 0; k < n; k++) {
        int i = want[k];
        assert(a.rk[i] == k);
        for (int j = 0; j < n; j++) {
            int lcp = 0, l = min(k, a.rk[j]), r = max(k, a.rk[j]);
            while (max(i, j) + lcp < n && s[i+lcp] == s[j+lcp]) lcp++;
            assert(lcp == (i == j ? n - i : st.query(l + 1, r)));
            if (k > 0 && j == want[k-1]) assert(a.height[k] == lcp);
        }
        for (int len = 1; i + len <= n; len++) subs.insert(s.substr(i, len));
        count += n - i - a.height[k];
    }
    assert((!n || !a.height[0]) && count == ll(subs.size()));
}
int main() {
    mt19937 rng(1503);
    for (string s : {"", "a", "banana", "aaaaaaa", "abababab"}) check(s);
    for (int r = 0; r < 500; r++) {
        string s(rng() % 32, 0);
        for (char& c : s) c = char(rng() % (r % 2 ? 3 : 256));
        check(s);
    }
}
