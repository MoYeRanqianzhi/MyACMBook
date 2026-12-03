#define main exampleMain
#include "../../code/tree/ex-edge-distance.cpp"
#undef main

int main() {
    ios::sync_with_stdio(false);
    mt19937 rng(93264);
    for (int round = 0; round < 160; ++round) {
        ostringstream input, expected;
        int n = 2 + rng() % 16;
        input << n << '\n';
        vector<vector<pii>> g(n);
        vector<ll> w(n);
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            w[i] = 1 + rng() % 1000000000;
            input << i + 1 << ' ' << p + 1 << ' ' << w[i] << '\n';
            g[p].emplace_back(i, i);
            g[i].emplace_back(p, i);
        }
        input << 31 << '\n';
        for (int k = 0; k < 31; ++k) {
            if (k && rng() % 2) {
                int i = 1 + rng() % (n - 1);
                w[i] = 1 + rng() % 1000000000;
                input << 1 << ' ' << i << ' ' << w[i] << '\n';
            } else {
                int u = rng() % n, v = rng() % n;
                input << 2 << ' ' << u + 1 << ' ' << v + 1 << '\n';
                vector<ll> d(n, -1);
                vector<int> q{u};
                d[u] = 0;
                for (int i = 0; i < n; ++i)
                    for (auto [y, id] : g[q[i]])
                        if (d[y] < 0)
                            d[y] = d[q[i]] + w[id], q.push_back(y);
                expected << d[v] << '\n';
            }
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
