#define main exampleMain
#include "../../code/number-theory/ex-coprime.cpp"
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
    mt19937 rng(522);
    for (int t = 0; t < 300; t++) {
        int n = 2 + rng() % 10, g = 0;
        vector<int> a(n);
        bool pairwise = true;
        ostringstream in;
        in << n << '\n';
        for (int i = 0; i < n; i++) {
            a[i] = t ? 1 + rng() % 100 : 1;
            in << a[i] << ' ';
            g = gcd(g, a[i]);
            for (int j = 0; j < i; j++)
                pairwise &= gcd(a[i], a[j]) == 1;
        }
        check(in.str(), pairwise ? "pairwise coprime\n"
                        : g == 1 ? "setwise coprime\n"
                                 : "not coprime\n");
    }
}
