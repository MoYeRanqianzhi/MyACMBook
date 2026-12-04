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

int brute(int n, int m, const set<pii>& start) {
    set<set<pii>> seen{start};
    queue<set<pii>> q;
    q.push(start);
    int ans = sz(start);
    while (!q.empty()) {
        auto board = q.front(); q.pop();
        ans = min(ans, sz(board));
        for (auto [x, y] : board) for (auto [u, v] : board) {
            if (abs(x - u) + abs(y - v) != 1) continue;
            pii end{2 * u - x, 2 * v - y};
            if (end.first < 1 || end.first > n || end.second < 1 || end.second > m)
                continue;
            if (board.count(end)) continue;
            auto next = board;
            next.erase({x, y}); next.erase({u, v}); next.insert(end);
            if (seen.insert(next).second) q.push(next);
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    assert(run(R"(3
3 4 5
2 2
1 2
1 4
3 4
1 1
1 3 3
1 1
1 2
1 3
2 1 1
2 1
)") == R"(2
3
1
)");
    mt19937 rng(6534);
    for (int rep = 0; rep < 420; ++rep) {
        int n = 1 + rng() % 6, m = 1 + rng() % 6;
        int k = 1 + rng() % min(6, n * m);
        set<pii> board;
        while (sz(board) < k) board.emplace(1 + rng() % n, 1 + rng() % m);
        ostringstream in;
        in << "1\n" << n << ' ' << m << ' ' << k << '\n';
        for (auto [x, y] : board) in << x << ' ' << y << '\n';
        assert(run(in.str()) == to_string(brute(n, m, board)) + "\n");
    }
}
