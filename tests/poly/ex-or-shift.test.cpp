#define main exampleMain
#include "../../code/poly/ex-or-shift.cpp"
#undef main

void check(string input, string want) {
    istringstream in(input);
    ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf());
    auto* oldOut = cout.rdbuf(out.rdbuf());
    exampleMain();
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    cin.clear();
    assert(out.str() == want);
}

int main() {
    mt19937 rng(716);
    for (int t = 0; t < 150; t++) {
        int n = 2 + rng() % 18, mx = 0;
        vector<int> a(n), b(n);
        ostringstream in;
        in << n << '\n';
        for (int& x : a) {
            x = t ? rng() % 32 : 0;
            in << x << ' ';
        }
        in << '\n';
        for (int& x : b) {
            x = t ? rng() % 32 : 31;
            in << x << ' ';
        }
        for (int s = 0; s < n; s++) {
            int v = 0;
            for (int i = 0; i < n; i++)
                v += (a[(i + s) % n] | b[i]);
            mx = max(mx, v);
        }
        check(in.str(), to_string(mx) + "\n");
    }
}
