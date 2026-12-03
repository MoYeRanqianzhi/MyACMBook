#define main exampleMain
#include "../../code/graph/ex-warp.cpp"
#undef main

int main() {
    ios::sync_with_stdio(false);
    mt19937 rng(93264);
    for (int round = 0; round < 160; ++round) {
        ostringstream input, expected;
        int h = 2 + rng() % 4, w = 2 + rng() % 4, n = h * w, s = rng() % n,
            t = (s + 1 + rng() % (n - 1)) % n;
        vector<string> a(h, string(w, '.'));
        for (auto &row : a)
            for (char &ch : row)
                if (rng() % 2)
                    ch = '#';
        a[s / w][s % w] = a[t / w][t % w] = '.';
        input << h << ' ' << w << '\n'
              << s / w + 1 << ' ' << s % w + 1 << '\n'
              << t / w + 1 << ' ' << t % w + 1 << '\n';
        for (auto row : a)
            input << row << '\n';
        vector<vector<int>> d(n, vector<int>(n, 99));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                int x = abs(i / w - j / w), y = abs(i % w - j % w);
                if (a[i / w][i % w] == '.' && a[j / w][j % w] == '.' && max(x, y) <= 2)
                    d[i][j] = (x + y > 1);
            }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        expected << (d[s][t] == 99 ? -1 : d[s][t]) << '\n';
        istringstream in(input.str());
        ostringstream out;
        auto *oldIn = cin.rdbuf(in.rdbuf());
        auto *oldOut = cout.rdbuf(out.rdbuf());
        assert(exampleMain() == 0);
        cin.rdbuf(oldIn);
        cout.rdbuf(oldOut);
        cin.clear();
        assert(out.str() == expected.str());
    }
}
