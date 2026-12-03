#define main exampleMain
#include "../../code/ds-adv/ex-triples.cpp"
#undef main

int main() {
    ios::sync_with_stdio(false);
    mt19937 rng(93264);
    for (int round = 0; round < 160; ++round) {
        ostringstream input, expected;
        int n = 1 + rng() % 13, q = 1 + rng() % 25;
        vector<int> a(n);
        input << n << ' ' << q << '\n';
        for (int &x : a) {
            x = 1 + rng() % min(n, 4);
            input << x << ' ';
        }
        input << '\n';
        while (q--) {
            int l = rng() % n, r = rng() % n;
            if (l > r)
                swap(l, r);
            input << l + 1 << ' ' << r + 1 << '\n';
            int ans = 0;
            for (int i = l; i <= r; ++i)
                for (int j = i + 1; j <= r; ++j)
                    for (int k = j + 1; k <= r; ++k)
                        ans += a[i] == a[j] && a[i] == a[k];
            expected << ans << '\n';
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
