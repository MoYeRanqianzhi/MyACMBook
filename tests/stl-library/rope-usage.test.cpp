#include "../prelude.h"
#include "../../code/stl-library/rope-usage.cpp"

int main() {
    ostringstream out;
    auto* prev = cout.rdbuf(out.rdbuf());
    ropeUsage();
    cout.rdbuf(prev);
    assert(out.str() == "e dae 3 10 20");

    mt19937 rng(140410);
    for (int n : {0, 1, 2, 37, 128, 257, 1800}) {
        vector<int> a(n);
        for (int& x : a) x = int(rng() % 41) - 20;
        rope<int> s, rev;
        for (int x : a) s.push_back(x);
        for (auto it = a.rbegin(); it != a.rend(); ++it) rev.push_back(*it);
        vector<rope<int>> versions = {s};
        vector<vector<int>> saved = {a};
        for (int step = 0; step < 110; ++step) {
            int l = step ? rng() % (n + 1) : 0, r = step ? rng() % (n + 1) : n;
            if (l > r) swap(l, r);
            reverseRange(s, rev, l, r);
            reverse(a.begin() + l, a.begin() + r);
            if (n && step % 2) {
                int i = rng() % n, x = int(rng() % 41) - 20;
                s.replace(i, x); rev.replace(n - 1 - i, x); a[i] = x;
            }
            assert(vector<int>(s.begin(), s.end()) == a);
            assert(equal(rev.begin(), rev.end(), a.rbegin(), a.rend()));
            versions.push_back(s); saved.push_back(a);
        }
        for (int i = 0; i < sz(saved); ++i)
            assert(vector<int>(versions[i].begin(), versions[i].end()) == saved[i]);
    }
}
