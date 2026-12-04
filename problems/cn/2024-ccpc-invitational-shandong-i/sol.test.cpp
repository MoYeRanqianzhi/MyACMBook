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

int main() {
    ios::sync_with_stdio(false);
    assert(run(R"(4
helloccpc
abcdcba
x
abc
)") == R"(3
0
0
-1
)");
    mt19937 rng(20240526);
    for (int rep = 0; rep < 1600; ++rep) {
        string s(1 + rng() % 18, 'a');
        for (char& c : s) c += rng() % 4;
        string rotated = s;
        int ans = -1;
        for (int d = 0; d < sz(s); ++d) {
            if (rotated.front() == rotated.back()) { ans = d; break; }
            rotate(rotated.begin(), rotated.begin() + 1, rotated.end());
        }
        assert(run("1\n" + s + "\n") == to_string(ans) + "\n");
    }
}
