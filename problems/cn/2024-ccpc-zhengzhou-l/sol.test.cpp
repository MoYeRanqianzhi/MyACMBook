#define main exampleMain
#include "sol.cpp"
#undef main

string run(const string& input) {
    istringstream in(input);
    ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf());
    auto* oldOut = cout.rdbuf(out.rdbuf());
    exampleMain();
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    cin.clear();
    return out.str();
}

pii point(int z) {
    int x = 0, y = 0;
    for (int bit = 1; z; bit *= 2, z /= 4) {
        x += (z % 2) * bit;
        y += (z / 2 % 2) * bit;
    }
    return {x, y};
}

int main() {
    ios::sync_with_stdio(false);
    assert(run(R"(4
17 20
0 63
38 40
998244353998244353 998244853998244853
)") == R"(1
0
6
2145186925057
)");
    mt19937 rng(9779);
    for (int rep = 0; rep < 800; ++rep) {
        int l = rng() % 130, r = l + 1 + rng() % 95;
        int best = 0;
        for (;; ++best) {
            auto [x, y] = point(l);
            auto [a, b] = point(best);
            bool ok = true;
            for (int d = 1; d <= r - l; ++d) {
                auto [xx, yy] = point(l + d);
                auto [aa, bb] = point(best + d);
                if (xx - x != aa - a || yy - y != bb - b) { ok = false; break; }
            }
            if (ok) break;
        }
        string input = "1\n" + to_string(l) + " " + to_string(r) + "\n";
        assert(run(input) == to_string(best) + "\n");
    }
}
