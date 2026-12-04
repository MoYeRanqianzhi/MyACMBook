#define main exampleMain
#include "sol.cpp"
#undef main

string run(const string& data) {
    istringstream in(data);
    ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf());
    auto* oldOut = cout.rdbuf(out.rdbuf());
    exampleMain();
    cin.rdbuf(oldIn); cout.rdbuf(oldOut); cin.clear();
    return out.str();
}

void check(const vector<pii>& intervals, const vector<int>& expected) {
    ostringstream data;
    data << sz(intervals) << '\n';
    for (auto [a, t] : intervals) data << a << ' ' << t << '\n';
    istringstream out(run(data.str()));
    for (int x : expected) {
        int y;
        assert((out >> y) && y == x);
    }
    string extra;
    assert(!(out >> extra));
}

int main() {
    ios::sync_with_stdio(false);
    check({{2,8}, {1,7}, {4,5}, {5,2}}, {0,0,1,2});
    check({{2,4}, {3,3}, {2,2}, {4,2}, {4,1}}, {0,1,1,2,3});
    check({{1000000000,1000000000}}, {0});
    mt19937 gen(2249);
    for (int rep = 0; rep < 400; ++rep) {
        int n = 1 + gen() % 14;
        set<pii> seen;
        while (sz(seen) < n) seen.emplace(1 + gen() % 7, 1 + gen() % 7);
        vector<pii> v(all(seen));
        shuffle(all(v), gen);
        vector<int> d(n, -1);
        auto depth = [&](auto&& self, int i) -> int {
            if (d[i] >= 0) return d[i];
            auto [l, t] = v[i];
            d[i] = 0;
            for (int j = 0; j < n; ++j) {
                auto [a, b] = v[j];
                if (i != j && a <= l && a + b >= l + t)
                    d[i] = max(d[i], 1 + self(self, j));
            }
            return d[i];
        };
        for (int i = 0; i < n; ++i) depth(depth, i);
        check(v, d);
    }
}
