#define main exampleMain
#include "../../code/poly/ex-power-sums.cpp"
#undef main

void check(string input, string want) {
    istringstream in(input);
    ostringstream out;
    auto* oldIn = cin.rdbuf(in.rdbuf());
    auto* oldOut = cout.rdbuf(out.rdbuf());
    exampleMain();
    cin.rdbuf(oldIn);
    cout.rdbuf(oldOut);
    cin.clear();
    assert(out.str() == want);
}

int main() {
    mt19937 rng(919);
    for (int t = 0; t < 250; t++) {
        int n = rng() % 90, m = rng() % 10, k = 1 + rng() % 12;
        vector<ll> a(n + 1);
        for (int i = 1; i <= n; i++) {
            ll v = 1;
            for (int j = 0; j < k; j++)
                v = v * i % MOD;
            a[i] = v;
        }
        for (int j = 0; j < m; j++) {
            auto b = a;
            for (int i = 1; i <= n; i++)
                b[i] = (b[i - 1] + a[i]) % MOD;
            a.swap(b);
        }
        check(to_string(n) + " " + to_string(m) + " " + to_string(k),
              to_string(a[n]) + "\n");
    }
    check("1000000000000000000 30 123456", "297085514\n");
}
