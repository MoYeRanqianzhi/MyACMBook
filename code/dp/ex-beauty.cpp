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

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int cases; cin >> cases;
    while (cases--) {
        int n; cin >> n;
        vector<array<ll,2>> a(n), f(n);
        for (auto& x : a) cin >> x[0] >> x[1];
        vector<vector<int>> g(n);
        for (int i = 1, u, v; i < n; ++i) {
            cin >> u >> v; --u; --v;
            g[u].push_back(v); g[v].push_back(u);
        }
        vector<int> p(n, -1), order{0};
        for (int i = 0; i < sz(order); ++i) {
            int u = order[i];
            for (int v : g[u]) if (v != p[u]) { p[v] = u; order.push_back(v); }
        }
        for (int i = n - 1; i > 0; --i) {
            int u = order[i], v = p[u];
            for (int t = 0; t < 2; ++t)  // 父亲的取值固定后，本边只计算一次
                f[v][t] += max(f[u][0] + abs(a[v][t] - a[u][0]),
                               f[u][1] + abs(a[v][t] - a[u][1]));
        }
        cout << max(f[0][0], f[0][1]) << '\n';
    }
    return 0;
}
