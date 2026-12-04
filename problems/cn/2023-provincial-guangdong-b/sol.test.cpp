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
    assert(run(R"(2
5
3 2 4 1 100
3
1 3
2 4
5 5
5
7 3 4 2 2
3
1 4
2 3
4 5
)") == R"(102
5
)");
    // 三个单点需求各要一座费用 10^9 的基站，总费用 3 * 10^9 超出 int。
    assert(run("1\n3\n1000000000 1000000000 1000000000\n3\n1 1\n2 2\n3 3\n")
           == "3000000000\n");
    mt19937 rng(6531);
    for (int rep = 0; rep < 600; ++rep) {
        int n = 1 + rng() % 10, m = 1 + rng() % 12;
        vector<int> price(n), masks(m);
        ostringstream in;
        in << "1\n" << n << '\n';
        for (int& x : price) { x = 1 + rng() % 20; in << x << ' '; }
        in << '\n' << m << '\n';
        for (int& mask : masks) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            in << l + 1 << ' ' << r + 1 << '\n';
            for (int j = l; j <= r; ++j) mask |= 1 << j;
        }
        int best = INF;
        for (int s = 0; s < (1 << n); ++s) {
            if (any_of(all(masks), [s](int x) { return (s & x) == 0; })) continue;
            int cost = 0;
            for (int j = 0; j < n; ++j) if (s >> j & 1) cost += price[j];
            best = min(best, cost);
        }
        assert(run(in.str()) == to_string(best) + "\n");
    }
}
