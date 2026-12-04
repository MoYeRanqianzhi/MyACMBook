#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) int((x).size())

const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fLL;
const int MOD = 1000000007;

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    auto bit = [m](int x, int y) { return 1ULL << (x * m + y); };
    ull start = 0;
    for (int i = 0; i < k; ++i) {
        int x, y;
        cin >> x >> y;
        start |= bit(x - 1, y - 1);
    }
    vector<array<ull, 3>> moves;
    const pii dirs[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    for (int x = 0; x < n; ++x) for (int y = 0; y < m; ++y) {
        for (auto [dx, dy] : dirs) {
            int u = x + 2 * dx, v = y + 2 * dy;
            if (u < 0 || u >= n || v < 0 || v >= m) continue;
            moves.push_back({bit(x, y), bit(x + dx, y + dy), bit(u, v)});
        }
    }
    auto search = [&](auto&& self, ull mask, int left) -> int {
        int best = left;
        for (auto [a, b, c] : moves) {
            // 起点和中点由有变无，落点由无变有。
            if ((mask & a) && (mask & b) && !(mask & c))
                best = min(best, self(self, mask ^ a ^ b ^ c, left - 1));
        }
        return best;
    };
    cout << search(search, start, k) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
