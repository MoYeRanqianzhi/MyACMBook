#define main exampleMain
#include "../../code/graph/ex-blocked.cpp"
#undef main

int main() {
    ios::sync_with_stdio(false);
    mt19937 rng(93264);
    for (int round = 0; round < 160; ++round) {
        ostringstream input, expected;
        int n = 2 + rng() % 6;
        vector<pii> e{{0, 1}};
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (i != j && pii(i, j) != pii(0, 1) && rng() % 4 == 0)
                    e.emplace_back(i, j);
        input << n << ' ' << sz(e) << '\n';
        for (auto [u, v] : e)
            input << u + 1 << ' ' << v + 1 << '\n';
        for (int s = 0; s < sz(e); ++s) {
            vector<vector<int>> d(n, vector<int>(n, 99));
            for (int i = 0; i < n; ++i)
                d[i][i] = 0;
            for (int k = 0; k < sz(e); ++k)
                if (k != s)
                    d[e[k].first][e[k].second] = 1;
            for (int k = 0; k < n; ++k)
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j)
                        d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            expected << (d[0].back() == 99 ? -1 : d[0].back()) << '\n';
        }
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
