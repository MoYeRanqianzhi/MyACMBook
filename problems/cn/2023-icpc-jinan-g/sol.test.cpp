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
    assert(run(R"(3
3 5
01100
10001
00010
2 1
1
1
2 3
001
001
)") == R"(4
0
2
)");
    // 全 0 矩阵每行都不受限制，答案是 2^r 取模；r = 40 时不取模会溢出。
    {
        int r = 40;
        string input = "1\n" + to_string(r) + " 3\n";
        for (int i = 0; i < r; ++i) input += "000\n";
        ll want = 1;
        for (int i = 0; i < r; ++i) want = want * 2 % MOD;
        assert(run(input) == to_string(want) + "\n");
    }
    mt19937 rng(7900);
    for (int rep = 0; rep < 720; ++rep) {
        int r = 1 + rng() % 8, c = 1 + rng() % 8;
        vector<string> a(r, string(c, '0'));
        ostringstream in;
        in << "1\n" << r << ' ' << c << '\n';
        for (auto& row : a) {
            for (char& ch : row) if (rng() % 5 == 0) ch = '1';
            in << row << '\n';
        }
        int ans = 0;
        for (int mask = 0; mask < (1 << r); ++mask) {
            vector<int> ones(c);
            for (int i = 0; i < r; ++i) for (int j = 0; j < c; ++j)
                ones[j] += a[i][(mask >> i & 1) ? c - 1 - j : j] == '1';
            ans += *max_element(all(ones)) <= 1;
        }
        assert(run(in.str()) == to_string(ans) + "\n");
    }
}
