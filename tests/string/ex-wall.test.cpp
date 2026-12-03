#define main exampleMain
#include "../../code/string/ex-wall.cpp"
#undef main

int main() {
    mt19937 rng(4129);
    for (int z = 0; z < 800; z++) {
        int n = 1 + rng() % 12, w = 1 + rng() % 10;
        vector<int> a(n), b(w);
        ostringstream input;
        input << n << ' ' << w << '\n';
        for (int& x : a) input << (x = 1 + rng() % 4) << ' ';
        for (int& x : b) input << (x = 1 + rng() % 4) << ' ';
        int want = 0;
        for (int i = 0; i + w <= n; i++) {
            bool ok = true;
            for (int k = 1; k < w; k++) ok &= a[i + k] - b[k] == a[i] - b[0];
            want += ok;
        }
        istringstream in(input.str()); ostringstream out;
        auto* ci = cin.rdbuf(in.rdbuf()); auto* co = cout.rdbuf(out.rdbuf());
        exampleMain(); cin.rdbuf(ci); cout.rdbuf(co); cin.clear();
        assert(out.str() == to_string(want) + "\n");
    }
}
