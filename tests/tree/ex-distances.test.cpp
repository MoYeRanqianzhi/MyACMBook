#define main exampleMain
#include "../../code/tree/ex-distances.cpp"
#undef main

int main() {
    ios::sync_with_stdio(false);
    mt19937 rng(93264);
    for (int round = 0; round < 160; ++round) {
        ostringstream input, expected;
        int n = 2 + rng() % 22;
        vector<vector<int>> g(n);
        input << n << '\n';
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            input << p + 1 << ' ' << i + 1 << '\n';
            g[p].push_back(i);
            g[i].push_back(p);
        }
        for (int s = 0; s < n; ++s) {
            vector<int> d(n, -1), q{s};
            d[s] = 0;
            for (int i = 0; i < n; ++i)
                for (int v : g[q[i]])
                    if (d[v] < 0)
                        d[v] = d[q[i]] + 1, q.push_back(v);
            expected << accumulate(all(d), 0LL) << '\n';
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
