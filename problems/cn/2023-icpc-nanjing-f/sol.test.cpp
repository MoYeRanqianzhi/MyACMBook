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

void check(const string& input, const string& answer) {
    istringstream in(input), out(answer);
    string token;
    int t;
    in >> t;
    while (t--) {
        int n, m;
        in >> n >> m;
        vector<vector<int>> ops(n);
        for (auto& row : ops) {
            int p;
            in >> p;
            row.resize(p);
            for (int& x : row) in >> x;
        }
        auto result = [&](const vector<int>& perm) {
            vector<int> a(m + 1);
            for (int id : perm) for (int x : ops[id - 1]) a[x] = id;
            return a;
        };
        vector<int> original(n);
        iota(all(original), 1);
        auto want = result(original), perm = original;
        assert(out >> token);
        if (token == "Yes") {
            for (int& x : perm) assert(out >> x);
            auto sorted = perm;
            sort(all(sorted));
            assert(sorted == original && perm != original && result(perm) == want);
        } else {
            assert(token == "No");
            while (next_permutation(all(perm))) assert(result(perm) != want);
        }
    }
    assert(!(out >> token));
}

int main() {
    ios::sync_with_stdio(false);
    string sample = R"(3
3 6
3 3 1 5
2 5 3
2 2 6
2 3
3 1 3 2
2 3 1
1 3
2 2 1
)";
    check(sample, R"(Yes
3 1 2
No
No
)");
    check(sample, run(sample));
    mt19937 rng(7738);
    for (int rep = 0; rep < 350; ++rep) {
        int n = 1 + rng() % 7, m = 1 + rng() % 8;
        ostringstream in;
        in << "1\n" << n << ' ' << m << '\n';
        for (int i = 0; i < n; ++i) {
            vector<int> ids(m);
            iota(all(ids), 1);
            shuffle(all(ids), rng);
            int p = 1 + rng() % m;
            in << p;
            for (int j = 0; j < p; ++j) in << ' ' << ids[j];
            in << '\n';
        }
        check(in.str(), run(in.str()));
    }
}
