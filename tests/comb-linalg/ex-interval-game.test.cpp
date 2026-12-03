#define main exampleMain
#include "../../code/comb-linalg/ex-interval-game.cpp"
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
    mt19937 rng(920);
    ostringstream in, out;
    in << 20 << '\n';
    for (int t = 0; t < 20; t++) {
        int n = 1 + rng() % 10;
        in << n << '\n';
        vector<pii> a(n);
        for (auto& [x, y] : a) {
            x = 1 + rng() % 8;
            y = x + 1 + rng() % (10 - x);
            in << x << ' ' << y << '\n';
        }
        vector<bool> win(1 << n);
        for (int mask = (1 << n) - 1; mask >= 0; mask--)
            for (int j = 0; j < n; j++) {
                bool ok = true;
                for (int i = 0; i < n; i++)
                    if (mask >> i & 1)
                        ok &= max(a[i].first, a[j].first) >=
                              min(a[i].second, a[j].second);
                if (ok && !win[mask | (1 << j)])
                    win[mask] = true;
            }
        out << (win[0] ? "Alice" : "Bob") << '\n';
    }
    check(in.str(), out.str());
}
