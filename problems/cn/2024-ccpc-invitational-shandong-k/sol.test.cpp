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

void check(int n, const string& text) {
    istringstream out(text);
    string token;
    assert(out >> token && token == "Yes");
    vector<vector<int>> a(n, vector<int>(n));
    set<int> used;
    for (auto& row : a) for (int& x : row) {
        assert(out >> x && 1 <= x && x <= 2 * n);
        used.insert(x);
    }
    assert(sz(used) == 2 * n && !(out >> token));
    int ways = 0;
    for (int x = 0; x < n; ++x) for (int z = x + 1; z < n; ++z) {
        for (int y = 0; y < n; ++y) for (int w = y + 1; w < n; ++w) {
            int p = a[x][y], q = a[z][y], r = a[x][w], s = a[z][w];
            ways += p != q && p != r && p != s && q != r && q != s && r != s;
        }
    }
    assert(ways == 1);
}

int main() {
    ios::sync_with_stdio(false);
    check(2, R"(Yes
1 2
3 4
)");
    check(2, run("2\n"));
    check(3, R"(Yes
3 2 6
4 3 3
3 1 5
)");
    check(3, run("3\n"));
    mt19937 rng(105385);
    for (int rep = 0; rep < 80; ++rep) {
        int n = 2 + rng() % 10;
        check(n, run(to_string(n) + "\n"));
    }
    for (int n = 2; n <= 50; ++n) check(n, run(to_string(n) + "\n"));
}
