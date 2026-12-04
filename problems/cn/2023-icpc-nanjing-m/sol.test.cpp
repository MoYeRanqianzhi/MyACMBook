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
6
1 2 3 4 5 6
2
1 2
3 3
5
100 10 1 10 100
1
3 100
)") == R"(1
4
180
)");
    mt19937 rng(7745);
    for (int rep = 0; rep < 550; ++rep) {
        int n = 1 + rng() % 14, q = 1 + rng() % 15;
        vector<int> a(n);
        ostringstream in, want;
        in << "1\n" << n << '\n';
        for (int& x : a) { x = 1 + rng() % 12; in << x << ' '; }
        in << '\n' << q << '\n';
        while (q--) {
            int pos = rng() % n, delta = 1 + rng() % 10;
            in << pos + 1 << ' ' << delta << '\n';
            a[pos] += delta;
            int volume = 0;
            // 逐层数水格：这一层最左和最右的实体柱之间，空格才会蓄水。
            for (int h = 1; h <= *max_element(all(a)); ++h) {
                int l = 0, r = n - 1;
                while (a[l] < h) ++l;
                while (a[r] < h) --r;
                for (int j = l + 1; j < r; ++j) volume += a[j] < h;
            }
            want << volume << '\n';
        }
        assert(run(in.str()) == want.str());
    }
}
