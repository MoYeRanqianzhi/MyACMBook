#include "../prelude.h"
#include "../../code/string/min-rotation.cpp"

void check(const string& s) {
    int first = 0;
    string best = s;
    for (int i = 1; i < sz(s); i++) {
        string t = s.substr(i) + s.substr(0, i);
        if (t < best) first = i, best = t;
    }
    assert(minRotation(s) == first);
}
int main() {
    for (int n = 0; n <= 10; n++) for (int mask = 0; mask < (1 << n); mask++) {
        string s(n, 'a');
        for (int i = 0; i < n; i++) s[i] += (mask >> i) & 1;
        check(s);
    }
    mt19937 rng(75125);
    for (int i = 0; i < 300; i++) {
        string s(rng() % 50, 0);
        for (char& c : s) c = char(rng());
        check(s);
    }
}
