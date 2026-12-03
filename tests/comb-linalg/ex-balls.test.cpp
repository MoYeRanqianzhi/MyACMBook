#define main exampleMain
#include "../../code/comb-linalg/ex-balls.cpp"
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
    mt19937 rng(788);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 7, m = rng() % 7, k = rng() % (n + 1);
        if (!n && !m)
            ++m;
        string balls(n, 'w');
        balls += string(m, 'b');
        sort(all(balls));
        int cnt = 0;
        do {
            int d = 0;
            bool ok = true;
            for (char c : balls) {
                d += c == 'w' ? 1 : -1;
                ok &= d <= k;
            }
            cnt += ok;
        } while (next_permutation(all(balls)));
        check(to_string(n) + " " + to_string(m) + " " + to_string(k),
              to_string(cnt) + "\n");
    }
}
