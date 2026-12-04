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
    assert(run(R"(3
5
451
114514
)") == R"(21
10251
7075858
)");
    // 质数 p 只有约数 1 和 p：前 p - 1 项都是 p，最后一项是 1，答案约 10^18。
    const ll p = 999999937;
    assert(run("1\n" + to_string(p) + "\n") == to_string((p - 1) * p + 1) + "\n");
    mt19937 rng(9531);
    for (int rep = 0; rep < 620; ++rep) {
        int n = rep < 150 ? rep + 1 : 1 + rng() % 180;
        ll sum = 0;
        for (int i = 1; i <= n; ++i) {
            int d = i;
            while (d >= 2 && n % d != 0) --d;
            sum += n / d;
        }
        assert(run("1\n" + to_string(n) + "\n") == to_string(sum) + "\n");
    }
}
