#define main exampleMain
#include "../../code/graph-adv/ex-through.cpp"
#undef main

int main() {
    ios::sync_with_stdio(false);
    mt19937 rng(93264);
    for (int round = 0; round < 160; ++round) {
        ostringstream input, expected;
        int n = 3 + rng() % 6;
        vector<int> p(n);
        iota(all(p), 0);
        shuffle(all(p), rng);
        int a = p[0], b = p[1], c = p[2];
        set<pii> e;
        for (int i = 1; i < n; ++i)
            e.emplace(rng() % i, i);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < i; ++j)
                if (rng() % 4 == 0)
                    e.emplace(j, i);
        input << n << ' ' << sz(e) << '\n'
              << a + 1 << ' ' << b + 1 << ' ' << c + 1 << '\n';
        vector<vector<int>> g(n);
        for (auto [u, v] : e) {
            input << u + 1 << ' ' << v + 1 << '\n';
            g[u].push_back(v);
            g[v].push_back(u);
        }
        auto dfs = [&](auto &&self, int u, int mask) -> bool {
            if (u == c)
                return mask >> b & 1;
            for (int v : g[u])
                if (!(mask >> v & 1) && self(self, v, mask | 1 << v))
                    return true;
            return false;
        };
        expected << (dfs(dfs, a, 1 << a) ? "Yes" : "No") << '\n';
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
