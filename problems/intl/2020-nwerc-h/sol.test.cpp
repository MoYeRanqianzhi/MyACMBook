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

void check(const vector<int>& a) {
    ostringstream input;
    input << sz(a) << '\n';
    for (int v : a) input << v << ' ';
    istringstream out(run(input.str()));
    vector<int> b(sz(a));
    for (int& x : b) assert(out >> x);
    string extra;
    assert(!(out >> extra));
    for (int i = 2; i < sz(b); ++i)
        assert(abs(b[i - 2] - b[i - 1]) <= abs(b[i - 1] - b[i]));
    assert(is_permutation(all(a), all(b)));
}

int main() {
    ios::sync_with_stdio(false);
    check({1, 3, 4});
    check({0, 0, 1, -1, -6, 3});
    check({-100000, 100000});
    check({7, 7, 7, 7});
    mt19937 gen(7680);
    for (int rep = 0; rep < 500; ++rep) {
        vector<int> a(2 + gen() % 15);
        for (int& x : a) x = int(gen() % 21) - 10;
        check(a);
    }
}
