#define main exampleMain
#include "../../code/graph-adv/ex-reachable.cpp"
#undef main

int main() {
    ios::sync_with_stdio(false);
    mt19937 rng(93264);
    for (int round = 0; round < 160; ++round) {
        ostringstream input, expected;
        int n = 1 + rng() % 35;
        vector<int> p(n);
        input << n << '\n';
        for (int &v : p) {
            v = rng() % n;
            input << v + 1 << ' ';
        }
        input << '\n';
        ll ans = 0;
        for (int s = 0; s < n; ++s) {
            set<int> seen;
            for (int u = s; seen.insert(u).second; u = p[u])
                ++ans;
        }
        expected << ans << '\n';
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
