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
4 5
6 12
1 3
6 15
8 1
3 100
3 200
4 300
6 100
)") == R"(Yes
No
)");
    assert(run("1\n3 1000000000\n2 1000000000\n2 1000000000\n2 1000000000\n")
           == "No\n");
    // k * day 达到 10^18：k 若按 int 相乘会溢出成负数，误判为 No。
    assert(run("1\n1 1000000000\n1000000000 1000000000\n") == "Yes\n");
    mt19937 rng(230604);
    for (int rep = 0; rep < 650; ++rep) {
        int n = 1 + rng() % 12, k = 1 + rng() % 10;
        vector<int> due(11);
        ostringstream in;
        in << "1\n" << n << ' ' << k << '\n';
        for (int i = 0; i < n; ++i) {
            int d = 1 + rng() % 10, b = 1 + rng() % 16;
            in << d << ' ' << b << '\n';
            due[d] += b;
        }
        int stock = 0;
        bool ok = true;
        for (int d = 1; d <= 10; ++d) {
            stock += k - due[d];
            if (stock < 0) ok = false;
        }
        assert(run(in.str()) == (ok ? "Yes\n" : "No\n"));
    }
}
