#define main exampleMain
#include "../../code/number-theory/ex-throne.cpp"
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
    mt19937 rng(772);
    ostringstream in, out;
    in << 500 << '\n';
    for (int t = 0; t < 500; t++) {
        int n = 2 + rng() % 90, s = 1 + rng() % (n - 1), k = 1 + rng() % 120;
        in << n << ' ' << s << ' ' << k << '\n';
        int x = s, ans = -1;
        for (int j = 1; j <= n; j++) {
            x = (x + k) % n;
            if (!x) {
                ans = j;
                break;
            }
        }
        out << ans << '\n';
    }
    check(in.str(), out.str());
}
